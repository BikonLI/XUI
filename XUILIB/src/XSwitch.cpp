#include "XSwitch.h"
#include <QPainter>
#include <QTimer>
#include <QMouseEvent>

XSwitch::XSwitch(QWidget* parent)
	: QPushButton(parent), _hasMove(false), _isCheck(false), _counter(0)
{
	_handleXAnimation = new QVariantAnimation(this);
	_backgroundColorAlphaAnimation = new QVariantAnimation(this);
	_animationGroup = new QParallelAnimationGroup(this);

	_handleXAnimation->setDuration(300);
	_handleXAnimation->setEasingCurve(QEasingCurve::InOutCubic);
	_backgroundColorAlphaAnimation->setDuration(300);
	_backgroundColorAlphaAnimation->setEasingCurve(QEasingCurve::InOutCubic);

	_animationGroup->addAnimation(_handleXAnimation);
	_animationGroup->addAnimation(_backgroundColorAlphaAnimation);

	connect(
		_handleXAnimation,
		&QVariantAnimation::valueChanged,
		[this](const QVariant& value) {
			_handleX = value;
			update();
		}
	);

	connect(
		_backgroundColorAlphaAnimation,
		&QVariantAnimation::valueChanged,
		[this](const QVariant& value) {
			_backgroundColorAlpha = value;
			update();
		}
	);

	connect(
		this,
		&QPushButton::toggled,
		[this](bool checked) {
			if (checked) {
				switchToCheck();
			}
			else {
				switchToUncheck();
			}
		}
	);

	QTimer::singleShot(1, [this] {
		_handleX = this->isChecked() ?
			qreal(this->rect().toRectF().width() - this->rect().toRectF().height() / 2) :
			qreal(this->rect().height() / 2);
		_backgroundColorAlpha = this->isChecked() ? 255 : 0;
		update();
		});
}

XSwitch::~XSwitch()
{
}

void XSwitch::setBackgroundColorChecked(const QColor& color)
{
	_backgroundColorChecked = color;
	update();
}

void XSwitch::setBackgroundColorUnChecked(const QColor& color)
{
	_backgroundColorUnChecked = color;
	update();
}

void XSwitch::setDuration(int ms)
{
	_handleXAnimation->setDuration(ms);
	_backgroundColorAlphaAnimation->setDuration(ms);
}

QColor XSwitch::backgroundColorChecked() const
{
	return _backgroundColorChecked;
}

QColor XSwitch::backgroundColorUnChecked() const
{
	return _backgroundColorUnChecked;
}

void XSwitch::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);
	paintBackground(painter);
	paintHandle(painter);
}

void XSwitch::mouseMoveEvent(QMouseEvent* event)
{
	QPushButton::mouseMoveEvent(event);
	_hasMove = true;

	//_animationGroup->stop();

	qreal x_min = qreal(this->rect().toRectF().height() / 2);
	qreal x_max = qreal(this->rect().toRectF().width() - this->rect().toRectF().height() / 2);

	qreal x_current = event->position().x();
	qreal ratio;

	if (x_min <= x_current && x_current <= x_max) {
		ratio = (x_current - x_min) / (x_max - x_min);
		_handleXAnimation->setStartValue(_handleX.toDouble());
		_handleXAnimation->setEndValue(x_current);
		_backgroundColorAlphaAnimation->setStartValue(_backgroundColorAlpha.toInt());
		_backgroundColorAlphaAnimation->setEndValue(int(ratio * 255));
		_animationGroup->start();

	}
	else if (x_current < x_min) {
		ratio = 0;
		_handleXAnimation->setStartValue(_handleX.toDouble());
		_handleXAnimation->setEndValue(x_min);
		_backgroundColorAlphaAnimation->setStartValue(_backgroundColorAlpha.toInt());
		_backgroundColorAlphaAnimation->setEndValue(0);
		_animationGroup->start();
	}
	else {
		ratio = 1;
		_handleXAnimation->setStartValue(_handleX.toDouble());
		_handleXAnimation->setEndValue(x_max);
		_backgroundColorAlphaAnimation->setStartValue(_backgroundColorAlpha.toInt());
		_backgroundColorAlphaAnimation->setEndValue(255);
		_animationGroup->start();
	}

	_isCheck = ratio >= 0.5 ? true : false;
	update();
}

void XSwitch::mouseReleaseEvent(QMouseEvent* event)
{
	QPushButton::mouseReleaseEvent(event);

	if (_hasMove) {
		this->setChecked(_isCheck);
		_hasMove = false;
	}

	if (this->isChecked()) {
		switchToCheck();
	}
	else {
		switchToUncheck();
	}
}

void XSwitch::paintBackground(QPainter& painter)
{
	qreal radius = this->rect().height() / static_cast<qreal>(2);
	painter.setPen(Qt::NoPen);
	painter.setBrush(_backgroundColorUnChecked);
	painter.drawRoundedRect(this->rect().toRectF(), radius, radius);

	QColor showColor = _backgroundColorChecked;
	showColor.setAlpha(_backgroundColorAlpha.toInt());
	painter.setPen(Qt::NoPen);
	painter.setBrush(showColor);
	QRectF totalRect = this->rect().toRectF();
	qreal x = totalRect.x();
	qreal y = totalRect.y();
	qreal w = _handleX.toDouble() + totalRect.height() / 2;
	qreal h = totalRect.height();
	totalRect.setRect(x, y, w, h);
	painter.drawRoundedRect(totalRect, radius, radius);
}

void XSwitch::paintHandle(QPainter& painter)
{
	qreal x = _handleX.toDouble();
	qreal y = this->rect().toRectF().center().y();
	qreal handleDiameter = this->rect().height() * 0.85;

	painter.setPen(Qt::NoPen);
	painter.setBrush(_handleColor);
	painter.drawEllipse(QPointF(x, y), handleDiameter / 2, handleDiameter / 2);
}

void XSwitch::switchToCheck()
{
	_handleXAnimation->setStartValue(
		_handleX.toDouble()
	);
	_handleXAnimation->setEndValue(
		qreal(this->rect().toRectF().width() - this->rect().toRectF().height() / 2)
	);

	_backgroundColorAlphaAnimation->setStartValue(
		_backgroundColorAlpha.toInt()
	);
	_backgroundColorAlphaAnimation->setEndValue(255);

	_animationGroup->start();
}

void XSwitch::switchToUncheck()
{
	_handleXAnimation->setStartValue(
		_handleX.toDouble()
	);
	_handleXAnimation->setEndValue(
		qreal(this->rect().toRectF().height() / 2)
	);

	_backgroundColorAlphaAnimation->setStartValue(
		_backgroundColorAlpha.toInt()
	);
	_backgroundColorAlphaAnimation->setEndValue(0);

	_animationGroup->start();
}

