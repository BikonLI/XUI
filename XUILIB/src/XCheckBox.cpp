#include "XCheckBox.h"
#include <QStyleOptionButton>
#include <QPainterPath>
#include <QAnimationGroup>
#include <QTimer>

XCheckBox::XCheckBox(QWidget* parent)
	: QCheckBox(parent)
{
	_innerAnimation = new QVariantAnimation(this);
	_maskAnimation = new QVariantAnimation(this);
	_animationGroup = new QSequentialAnimationGroup(this);
	_innerAnimation->setDuration(150);
	_innerAnimation->setEasingCurve(QEasingCurve::InOutQuad);
	_maskAnimation->setDuration(150);
	_maskAnimation->setEasingCurve(QEasingCurve::InOutQuad);
	_animationGroup->addAnimation(_innerAnimation);
	_animationGroup->addAnimation(_maskAnimation);

	_setMaskShow(false);
	_setCheckShow(false);
	_setNoneShow(false);

	connect(_innerAnimation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
		if (_innerAnimation->state() != QAbstractAnimation::Running)
			return;
		_opacityOfInner = value;
		update();
		});

	connect(_maskAnimation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
		if (_maskAnimation->state() != QAbstractAnimation::Running)
			return;
		_widthOfMask = value;
		update();
		});

	connect(
		this,
		&QCheckBox::checkStateChanged,
		this,
		&XCheckBox::startAnimation
	);
}

XCheckBox::~XCheckBox()
{
}

void XCheckBox::setColor(const QColor& color)
{
	_maskColor = color;
	update();
}

void XCheckBox::setCheckMarkColor(const QColor& color)
{
	_checkMarkColor = color;
	update();
}

void XCheckBox::setBorderWidth(int width)
{
	_borderWidth = width;
	update();
}

void XCheckBox::setCheckBoxWidth(int width)
{
	_checkBoxWidth = width;
	update();
}

void XCheckBox::setAnimationDuration(int duration_ms)
{
	_innerAnimation->setDuration(duration_ms);
	_maskAnimation->setDuration(duration_ms);
}

QColor XCheckBox::color() const
{
	return _maskColor;
}

QColor XCheckBox::checkMarkColor() const
{
	return _checkMarkColor;
}

int XCheckBox::borderWidth() const
{
	return _borderWidth;
}

int XCheckBox::checkBoxWidth() const
{
	return _checkBoxWidth;
}

void XCheckBox::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	boxRect();
	paintBorder(painter);
	paintInner(painter);
	paintCheckMark(painter);
	paintNone(painter);
	paintMask(painter);
	paintText(painter);
}

void XCheckBox::paintBorder(QPainter& painter)
{
	painter.setPen(QPen(color(), borderWidth()));
	painter.setBrush(Qt::NoBrush);

	painter.drawRect(_boxRect);
}

void XCheckBox::paintInner(QPainter& painter)
{
	//Qt::CheckState state = QCheckBox::checkState();
	//if (state != Qt::Checked && state != Qt::PartiallyChecked) return;

	painter.setPen(Qt::NoPen);
	QColor innerColor = color();
	innerColor.setAlpha(_opacityOfInner.value<int>());
	painter.setBrush(innerColor);
	painter.drawRect(_boxRect);
}

void XCheckBox::paintCheckMark(QPainter& painter)
{
	//Qt::CheckState state = QCheckBox::checkState();
	//if (state != Qt::Checked) return;

	painter.save();

	qreal side = _boxRect.width();
	qreal stroke = side * 0.12;
	qreal shortLen = side * 0.30;
	qreal longLen = shortLen * 2.0;

	QPen pen(_checkShowColor);
	pen.setWidthF(stroke);
	pen.setCapStyle(Qt::SquareCap);
	pen.setJoinStyle(Qt::MiterJoin);
	painter.setPen(pen);
	painter.setBrush(Qt::NoBrush);

	QPointF center = _boxRect.center();
	double root_2 = sqrt(2);
	center.setX(borderWidth() + (double)(side - shortLen * 1.5 * root_2) / 2);
	painter.translate(center);
	painter.rotate(-45.0);
	painter.drawLine(
		QPointF(0, 0),
		QPointF(0, shortLen)
	);
	painter.drawLine(
		QPointF(0, shortLen),
		QPointF(longLen, shortLen)
	);

	painter.restore();
}

void XCheckBox::paintNone(QPainter& painter)
{
	//Qt::CheckState state = QCheckBox::checkState();
	//if (state != Qt::PartiallyChecked) return;

	qreal stroke = _boxRect.width() * 0.12;
	qreal length = _boxRect.width() * 2.0 / 3.0;

	QPen pen(_noneShowColor);
	pen.setWidthF(stroke);
	pen.setCapStyle(Qt::RoundCap);
	pen.setJoinStyle(Qt::MiterJoin);
	painter.setPen(pen);
	painter.setBrush(Qt::NoBrush);

	QPointF center = _boxRect.center();
	qreal x1 = center.x() - length / 2.0;
	qreal x2 = center.x() + length / 2.0;
	qreal y = center.y();

	painter.drawLine(QPointF(x1, y), QPointF(x2, y));
}

void XCheckBox::paintMask(QPainter& painter)
{
	QRectF maskRect(
		_boxRect.right() - _widthOfMask.value<qreal>(), // 左边随动画移动
		_boxRect.y(),
		_widthOfMask.value<qreal>(),                    // 宽度随动画变化
		_boxRect.height()
	);

	painter.setPen(Qt::NoPen);
	painter.setBrush(_maskShowColor);
	painter.drawRect(maskRect);
}

void XCheckBox::paintText(QPainter& painter)
{
	QStyleOptionButton opt;
	initStyleOption(&opt);

	int spacing = 8;
	QRect indicatorRect = _boxRect.toRect();

	QRect textRect(
		indicatorRect.right() + spacing,
		0,
		width() - indicatorRect.right() - spacing,
		height()
	);

	style()->drawItemText(
		&painter,
		textRect,
		Qt::AlignVCenter | Qt::AlignLeft,
		opt.palette,
		opt.state & QStyle::State_Enabled,
		opt.text,
		QPalette::WindowText
	);
}

void XCheckBox::boxRect()
{
	QRect r = rect();

	int border = borderWidth();
	int desiredSide = checkBoxWidth();
	int maxSide =
		qMax(0, qMin(r.width(), r.height()) - 2 * border);
	int side = qMin(desiredSide, maxSide);
	int x = border;
	int y = (r.height() - side) / 2;

	_boxRect.setRect(x, y, side, side);
}

void XCheckBox::startAnimation(Qt::CheckState state)
{
	disconnect(conn1);
	disconnect(conn2);
	disconnect(conn3);
	disconnect(conn4);
	disconnect(conn5);

	if (QCheckBox::isTristate()) {
		finalState(state == Qt::Unchecked ? Qt::Checked : Qt::CheckState(state - 1));
		if (state == Qt::PartiallyChecked) {
			_setMaskShow(false);
			_setCheckShow(false);
			_setNoneShow(false);
			update();

			_opacityOfInner = 0;
			_innerAnimation->setStartValue(0);
			_innerAnimation->setEndValue(255);
			_widthOfMask = _boxRect.width();
			_maskAnimation->setStartValue(_boxRect.width());
			_maskAnimation->setEndValue(qreal(0));

			_animationGroup->removeAnimation(_maskAnimation);
			_animationGroup->removeAnimation(_innerAnimation);

			_animationGroup->addAnimation(_innerAnimation);
			_animationGroup->addAnimation(_maskAnimation);

			conn1 = connect(
				_innerAnimation,
				&QVariantAnimation::finished,
				this,
				[this]() {
					_setMaskShow(true);
					_setCheckShow(false);
					_setNoneShow(true);

					disconnect(conn1);
				});

			_animationGroup->start();
			return;
		}
		else if (state == Qt::Checked) {

			_setMaskShow(true);
			_setCheckShow(true);
			_setNoneShow(false);
			update();

			_maskAnimation->setStartValue(_boxRect.width());
			_maskAnimation->setEndValue(qreal(0));

			_maskAnimation->start();
			return;
		}
		else {

			_setMaskShow(true);
			_setCheckShow(true);
			_setNoneShow(false);
			update();

			_maskAnimation->setStartValue(qreal(0));
			_maskAnimation->setEndValue(_boxRect.width());

			_innerAnimation->setStartValue(255);
			_innerAnimation->setEndValue(0);

			_animationGroup->stop();
			_maskAnimation->stop();
			_innerAnimation->stop();

			_animationGroup->removeAnimation(_maskAnimation);
			_animationGroup->removeAnimation(_innerAnimation);
			_animationGroup->addAnimation(_maskAnimation);
			_animationGroup->addAnimation(_innerAnimation);

			conn4 = connect(
				_maskAnimation,
				&QVariantAnimation::finished,
				this,
				[this]() {

					_setMaskShow(false);
					_setCheckShow(false);
					_setNoneShow(false);

					disconnect(conn4);
				});

			_animationGroup->start();
			return;
		}
	}
	else {
		finalState(state == Qt::Unchecked ? Qt::Checked : Qt::Unchecked);
		if (state == Qt::Checked) {
			_setMaskShow(false);
			_setCheckShow(false);
			_setNoneShow(false);
			update();

			_opacityOfInner = 0;
			_innerAnimation->setStartValue(0);
			_innerAnimation->setEndValue(255);
			_widthOfMask = _boxRect.width();
			_maskAnimation->setStartValue(_boxRect.width());
			_maskAnimation->setEndValue(qreal(0));

			_animationGroup->removeAnimation(_maskAnimation);
			_animationGroup->removeAnimation(_innerAnimation);

			_animationGroup->addAnimation(_innerAnimation);
			_animationGroup->addAnimation(_maskAnimation);

			conn1 = connect(
				_innerAnimation,
				&QVariantAnimation::finished,
				this,
				[this]() {
					_setMaskShow(true);
					_setCheckShow(true);
					_setNoneShow(false);

					disconnect(conn1);
				});

			_animationGroup->start();
			return;
		}
		else {
			_setMaskShow(true);
			_setCheckShow(true);
			_setNoneShow(false);
			update();

			_maskAnimation->setStartValue(qreal(0));
			_maskAnimation->setEndValue(_boxRect.width());

			_innerAnimation->setStartValue(255);
			_innerAnimation->setEndValue(0);

			_animationGroup->stop();
			_maskAnimation->stop();
			_innerAnimation->stop();

			_animationGroup->removeAnimation(_maskAnimation);
			_animationGroup->removeAnimation(_innerAnimation);
			_animationGroup->addAnimation(_maskAnimation);
			_animationGroup->addAnimation(_innerAnimation);

			conn4 = connect(
				_maskAnimation,
				&QVariantAnimation::finished,
				this,
				[this]() {

					_setMaskShow(false);
					_setCheckShow(false);
					_setNoneShow(false);

					disconnect(conn4);
				});

			_animationGroup->start();
			return;
		}
	}
}

void XCheckBox::finalState(Qt::CheckState state)
{
	switch (state)
	{
	case Qt::Unchecked:
	{
		_setMaskShow(false);
		_setCheckShow(false);
		_setNoneShow(false);
		_opacityOfInner = 0;
		break;
	}
		
	case Qt::PartiallyChecked:
	{
		_setMaskShow(false);
		_setCheckShow(false);
		_setNoneShow(true);
		_opacityOfInner = 255;
		break;
	}
	case Qt::Checked:
	{
		_setMaskShow(false);
		_setCheckShow(true);
		_setNoneShow(false);
		_opacityOfInner = 255;
		break;
	}
	default:
		break;
	}

	update();
}

void XCheckBox::_setMaskShow(bool show)
{
	_maskShowColor = _maskColor;
	if (show) {
		_maskShowColor.setAlpha(255);
	}
	else {
		_maskShowColor.setAlpha(0);
	}
}

void XCheckBox::_setCheckShow(bool show)
{
	_checkShowColor = _checkMarkColor;
	if (show) {
		_checkShowColor.setAlpha(255);
	}
	else {
		_checkShowColor.setAlpha(0);
	}
}

void XCheckBox::_setNoneShow(bool show)
{
	_noneShowColor = _checkMarkColor;
	if (show) {
		_noneShowColor.setAlpha(255);
	}
	else {
		_noneShowColor.setAlpha(0);
	}
}
