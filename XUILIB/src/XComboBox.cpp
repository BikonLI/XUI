#include "XComboBox.h"
#include "XInkWell.h"
#include <QPainter>
#include <QPainterPath>
#include <QAbstractItemView>
#include <QVariantAnimation>
#include <QParallelAnimationGroup>
#include <QTimer>

XComboBox::XComboBox(QWidget* parent)
	: QComboBox(parent)
{
	setBorderRadius(4);
	setBorderWidth(2);
	_arrowWidget = new XArrow(this);
	_arrowWidget->setAngle(0.0);

	_popupAnimation = new QVariantAnimation(this);
	_arrowAnimation = new QVariantAnimation(this);
	_popupAnimationGroup = new QParallelAnimationGroup(this);
	_popupAnimation->setDuration(300);
	_arrowAnimation->setDuration(300);
	_popupAnimationGroup->addAnimation(_popupAnimation);
	_popupAnimationGroup->addAnimation(_arrowAnimation);

	connect(
		_popupAnimation,
		&QVariantAnimation::valueChanged,
		this,
		[this](const QVariant& value) {
			_popupHeight = value;
			this->view()->window()->setFixedHeight(value.toInt());
		}
	);

	connect(
		_arrowAnimation,
		&QVariantAnimation::valueChanged,
		this,
		[this](const QVariant& value) {
			_arrowAngle = value;
			_arrowWidget->setAngle(value.toDouble());
		}
	);

	//connect(
	//	_popupAnimation,
	//	&QParallelAnimationGroup::finished,
	//	this,
	//	[this]() {
	//		qDebug() << "hidePopup finished";
	//		QComboBox::hidePopup();
	//	}
	//);

	QString qss = QString(R"(
    QComboBox QAbstractItemView::item {
        min-height: 24px;
        min-width: 20px;
        background-color: %1;
    }

    QComboBox QAbstractItemView::item:selected {
        background-color: %2;
    }
)")
.arg(UNCHECKED_COLOR.name())
.arg(CHECKED_COLOR.name());

	setStyleSheet(qss);
}

XComboBox::~XComboBox()
{
}

void XComboBox::setBackgroundColor(const QColor& color)
{
	_backgroundColor = color;
	update();
}

void XComboBox::setBorderColor(const QColor& color)
{
	_borderColor = color;
	update();
}

void XComboBox::setBorderRadius(int radius)
{
	if (radius < 0) {
		int width = this->width();
		int height = this->height();
		int min = std::min(width, height);

		_borderRadius = min / 2;
	}
	else {
		_borderRadius = radius;
	}

	update();
}

void XComboBox::setBorderWidth(int width)
{
	_borderWidth = width;
}

void XComboBox::setDuration(int msec)
{
	_popupAnimation->setDuration(msec);
	_arrowAnimation->setDuration(msec);
}

void XComboBox::setArrowX(double x)
{
	_arrowX = std::clamp(x, 0.0, 1.0);
	update();
}

QColor XComboBox::backgroundColor() const
{
	return _backgroundColor;
}

QColor XComboBox::borderColor() const
{
	return _borderColor;
}

int XComboBox::borderRadius() const
{
	return _borderRadius;
}

int XComboBox::borderWidth() const
{
	return _borderWidth;
}

void XComboBox::showPopup()
{
	QComboBox::showPopup();
	_arrowAnimation->setStartValue(_arrowAngle.toDouble());
	_arrowAnimation->setEndValue(180.0);
	_arrowAnimation->setEasingCurve(QEasingCurve::InCubic);
	_arrowAnimation->start();

	//_popupAnimation->setStartValue(0);
	//_popupAnimation->setEndValue(view()->window()->height());
	//_popupAnimation->setEasingCurve(QEasingCurve::InCubic);

	//_popupAnimationGroup->start();
}

void XComboBox::hidePopup()
{
	QComboBox::hidePopup();
	_arrowAnimation->setStartValue(_arrowAngle.toDouble());
	_arrowAnimation->setEndValue(0.0);
	_arrowAnimation->setEasingCurve(QEasingCurve::OutCubic);
	_arrowAnimation->start();

	//_popupAnimation->setStartValue(view()->window()->height());
	//_popupAnimation->setEndValue(0);
	//_popupAnimation->setEasingCurve(QEasingCurve::OutCubic);
	//_popupAnimationGroup->start();
}

void XComboBox::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHints(
		QPainter::Antialiasing |
		QPainter::TextAntialiasing |
		QPainter::SmoothPixmapTransform
	);

	painter.save();
	const qreal bw = this->borderWidth();
	const qreal radius = this->borderRadius();

	QRectF rect = this->rect();
	rect.adjust(bw / 2.0, bw / 2.0, -bw / 2.0, -bw / 2.0);

	QPainterPath path;
	path.addRoundedRect(rect, radius, radius);

	painter.setPen(Qt::NoPen);
	painter.setBrush(this->backgroundColor());
	painter.drawPath(path);

	QPen pen(this->borderColor(), bw);
	pen.setJoinStyle(Qt::RoundJoin);
	pen.setCapStyle(Qt::RoundCap);
	pen.setCosmetic(false);

	painter.setBrush(Qt::NoBrush);
	painter.setPen(pen);
	painter.drawPath(path);
	painter.restore();

	QStyleOptionComboBox opt;
	initStyleOption(&opt);

	style()->drawControl(QStyle::CE_ComboBoxLabel, &opt, &painter, this);
}

void XComboBox::resizeEvent(QResizeEvent* event)
{
	QRect rect = this->rect();
	QRect whRect = _arrowWidget->rect();
	_arrowWidget->setGeometry(
		(rect.width() - borderWidth()) * _arrowX,
		(rect.height() - whRect.height()) * 0.5,
		whRect.width(),
		whRect.height()
	);
}

bool XComboBox::eventFilter(QObject* watched, QEvent* event)
{
	return false;
}


XComboBox::XArrow::XArrow(QWidget* parent)
	: QWidget(parent)
{
	int i = 0;
	setFixedSize(24, 24);
	setAngle(0.0);
	setAttribute(Qt::WA_TransparentForMouseEvents);
}

void XComboBox::XArrow::setAngle(double angle)
{
	_angle = angle;
	update();
}

double XComboBox::XArrow::angle() const
{
	return _angle.toDouble();
}

void XComboBox::XArrow::paintEvent(QPaintEvent* event)
{
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing, true);

	QPen pen;
	pen.setColor(Qt::black);
	pen.setWidthF(2.0);
	pen.setCapStyle(Qt::RoundCap);
	pen.setJoinStyle(Qt::RoundJoin);
	p.setPen(pen);

	qreal len = qMin(width(), height()) * 0.3;
	QPointF center(width() / 2.0, height() / 2.0);
	p.translate(center);

	qreal one_4_len = len * 0.25;
	qreal three_4_len = len * 0.75;
	p.rotate(_angle.toDouble() + 45.0);
	p.drawLine(QPointF(one_4_len, one_4_len), QPointF(-three_4_len, one_4_len));
	p.drawLine(QPointF(one_4_len, one_4_len), QPointF(one_4_len, -three_4_len));
}
