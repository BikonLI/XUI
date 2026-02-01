#include "XButton.h"
#include <QTimer>
#include <QPainter>
#include <QPainterPath>
#include <QAbstractButton>
#include <QStyleOption>
#include <QVariantAnimation>

XButton::XButton(QWidget* parent)
	: QPushButton(parent)
{
	initInkWell();
	connect(
		this,
		&QPushButton::clicked,
		this,
		&XButton::colorTrans
	);
}

XButton::XButton(const QString& text, QWidget* parent)
	: QPushButton(text, parent)
{
	initInkWell();
	connect(
		this,
		&QPushButton::clicked,
		this,
		&XButton::colorTrans
	);
}

XButton::~XButton()
{
}

void XButton::setBackgroundColor(const QColor& color)
{
	_normalColor = color;
	update();
}

void XButton::setCheckedColor(const QColor& color)
{
	_checkedColor = color;
	update();
}

void XButton::setBorderColor(const QColor& color)
{
	_inkWell->setBorderColor(color);
}

void XButton::setBorderWidth(int width)
{
	_inkWell->setBorderWidth(width);
}

void XButton::setBorderRadius(int radius)
{
	_inkWell->setBorderRadius(radius);
}

void XButton::setRippleDurationRatio(double ratio)
{
	_inkWell->setDurationRatio(ratio);
}

void XButton::setColorTransitionDuration(int ms)
{
	_colorTransitionDuration = ms;
}

int XButton::borderWidth() const
{
	return _inkWell->borderWidth();
}

int XButton::borderRadius() const
{
	return _inkWell->borderRadius();
}

double XButton::rippleDurationRatio() const
{
	return _inkWell->durationRatio();
}

int XButton::colorTransitionDuration() const
{
	return _colorTransitionDuration;
}

QColor XButton::backgroundColor() const
{
	return _normalColor;
}

QColor XButton::checkedColor() const
{
	return _checkedColor;
}

void XButton::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHints(
		QPainter::Antialiasing |
		QPainter::TextAntialiasing |
		QPainter::SmoothPixmapTransform
	);

	painter.setRenderHint(QPainter::Antialiasing, true);

	const qreal bw = borderWidth();
	const qreal radius = borderRadius();

	QRectF rect = this->rect();
	rect.adjust(bw / 2, bw / 2, -bw / 2, -bw / 2);
	QPainterPath path;
	path.addRoundedRect(rect, radius, radius);

	painter.setPen(Qt::NoPen);
	painter.setBrush(_currentColor.value<QColor>());
	painter.drawPath(path);

	QStyleOptionButton opt;
	initStyleOption(&opt);

	opt.state &= ~QStyle::State_Sunken;

	style()->drawControl(
		QStyle::CE_PushButtonLabel,
		&opt,
		&painter,
		this
	);
}

//void XButton::mouseReleaseEvent(QMouseEvent* event)
//{
//	QPushButton::mouseReleaseEvent(event);
//	colorTrans();
//}

void XButton::initInkWell()
{
	_layout = new QVBoxLayout(this);
	_inkWell = new XInkWell(this);
	_inkWell->setBackgroundColor(QColor(0, 0, 0, 0));
	_inkWell->setBorderColor(_borderColor);

	_layout->addWidget(_inkWell);
	setLayout(_layout);
	_layout->setContentsMargins(QMargins(0, 0, 0, 0));

	QTimer::singleShot(0, this, [this]() {
		_inkWell->setBorderWidth(2);
		_inkWell->setBorderRadius(-1);
		});

	_colorAnimation = new QVariantAnimation(this);
	_colorAnimation->setEasingCurve(QEasingCurve::InOutQuad);

	connect(
		_colorAnimation,
		&QVariantAnimation::valueChanged,
		this,
		[this](const QVariant& value) {
			_currentColor = value;
			update();
		}
	);

	QTimer::singleShot(0, this, [this]() {
		_currentColor = (isCheckable() && isChecked()) ?
			QVariant(checkedColor()) :
			QVariant(backgroundColor());
		update();
		});
}

void XButton::colorTrans()
{
	_colorAnimation->setDuration(_colorTransitionDuration);
	_colorAnimation->setStartValue(_currentColor);
	_colorAnimation->setEndValue((
		isCheckable() && isChecked()) ?
		QVariant(checkedColor()) :
		QVariant(backgroundColor()));

	_colorAnimation->start();
}

