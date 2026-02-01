#include "XSlider.h"
#include <QPainter>
#include <QStyleOption>
#include <QLineEdit>
#include <QPushButton>
#include <QBoxLayout>
#include <QMouseEvent>
#include <QTimer>

XThumb::XThumb() : _radius(8), _color(Qt::darkBlue) {}

void XThumb::setRadius(int radius)
{
	_radius = radius;
}

void XThumb::setColor(QColor color)
{
	_color = color;
}

int XThumb::radius() const
{
	return _radius;
}

QColor XThumb::color() const
{
	return _color;
}

XTrack::XTrack()
{
}

void XTrack::setWidth(int width)
{
	_width = width;
}

void XTrack::setLeftColor(QColor color)
{
	_leftColor = color;
}

void XTrack::setRightColor(QColor color)
{
	_rightColor = color;
}

void XTrack::setMiddle(double middle)
{
	_middle = middle;
}

int XTrack::width() const
{
	return _width;
}

QColor XTrack::leftColor() const
{
	return _leftColor;
}

QColor XTrack::rightColor() const
{
	return _rightColor;
}

double XTrack::middle() const
{
	return _middle;
}

// spi
XHSlider_spi::XHSlider_spi(QWidget* parent)
	: QSpinBox(parent)
{
	QLineEdit* edit = this->lineEdit();
	edit->setVisible(false);
	edit->hide();

	_track = new X::XTrack_impl(this);
	_thumb = new X::XThumb_impl(this);
	animation = new QPropertyAnimation(this, "ratio", this);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(dynamic_cast<QWidget*>(_track));
	layout->setContentsMargins(QMargins(0, 0, 0, 0));
	setLayout(layout);

	connect(this, &QSpinBox::valueChanged, this, [this] {
		double ratio_dst =
			double(QSpinBox::value() - QSpinBox::minimum()) /
			double(QSpinBox::maximum() - QSpinBox::minimum());

		animation->setDuration(abs(ratio_dst - ratio()) * 800);
		animation->setEasingCurve(QEasingCurve::InOutCubic);
		animation->setStartValue(ratio());
		animation->setEndValue(ratio_dst);
		animation->start();
		});

	connect(this, &XHSlider_spi::ratioChanged, this, &XHSlider_spi::_moveThumbByValue);

	QTimer::singleShot(0, this, [this]() {
		_moveThumbByValue(
			double(QSpinBox::value() - QSpinBox::minimum()) /
			double(QSpinBox::maximum() - QSpinBox::minimum())
		);
		});
}

XHSlider_spi::~XHSlider_spi()
{
}

void XHSlider_spi::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

	QStyleOption opt;
	opt.initFrom(this);
	style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void XHSlider_spi::resizeEvent(QResizeEvent* event)
{
	emit setRatio(double(QSpinBox::value() - QSpinBox::minimum()) / double(QSpinBox::maximum() - QSpinBox::minimum()));
}

void XHSlider_spi::mousePressEvent(QMouseEvent* event)
{
	setIsDragging(true);
	QSpinBox::mousePressEvent(event);
	QPoint p_press = event->pos();
	int x = p_press.x();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();
	int thumb_w = dynamic_cast<QWidget*> (_thumb)->width();
	double ratio = double(x - thumb_w / 2) / double(QSpinBox::width() - thumb_w);
	int newValue = int(ratio * (maxValue - minValue)) + minValue;
	QSpinBox::setValue(newValue);
	event->accept();
}

void XHSlider_spi::mouseMoveEvent(QMouseEvent* event)
{
	QSpinBox::mouseMoveEvent(event);
	if (!isDragging()) {
		return;
	}
	QPoint p_move = event->pos();
	int x = p_move.x();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();
	int thumb_w = dynamic_cast<QWidget*> (_thumb)->width();
	double ratio = double(x - thumb_w / 2) / double(QSpinBox::width() - thumb_w);
	int newValue = int(ratio * (maxValue - minValue)) + minValue;
	QSpinBox::setValue(newValue);

	event->accept();
}

void XHSlider_spi::mouseReleaseEvent(QMouseEvent* event)
{
	setIsDragging(false);
	QSpinBox::mouseReleaseEvent(event);

	event->accept();
}

void XHSlider_spi::_moveThumbByValue(double ratio)
{
	int currentValue = QSpinBox::value();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();

	QWidget* wid = dynamic_cast<QWidget*>(_thumb);
	QRect thumbRect = wid->geometry();
	int x, y, w, h;
	thumbRect.getRect(&x, &y, &w, &h);

	int offsetX = int(ratio * (QSpinBox::width() - w));
	int offsetY = int(QSpinBox::height() / 2);

	thumbRect.setRect(offsetX, offsetY - h / 2, w, h);
	wid->setGeometry(thumbRect);
	_track->setMiddle(ratio);

	layout()->setContentsMargins(w / 2, 0, w / 2, 0);

	update();
}

void XHSlider_spi::setTrackWidth(int width)
{
	_track->setWidth(width);
}

void XHSlider_spi::setThumbRadius(int radius)
{
	_thumb->setRadius(radius);
}

void XHSlider_spi::setLeftColor(QColor color)
{
	_track->setLeftColor(color);
}

void XHSlider_spi::setRightColor(QColor color)
{
	_track->setRightColor(color);
}

void XHSlider_spi::setThumb(XThumb* thumb)
{
	_thumb = thumb;
}

void XHSlider_spi::setTrack(XTrack* track)
{
	_track = track;
}

void XHSlider_spi::setIsDragging(bool dragging)
{
	if (_isDragging != dragging) {
		_isDragging = dragging;
		if (dragging) {
			emit startDrag();
		}
		else {
			emit endDrag();
		}
	}
}

void XHSlider_spi::setRatio(double ratio)
{
	if (_ratio != ratio) {
		_ratio = ratio;
		emit ratioChanged(ratio);
	}
}

int XHSlider_spi::trackWidth() const
{
	return _track->width();
}

int XHSlider_spi::thumbRadius() const
{
	return _thumb->radius();
}

bool XHSlider_spi::isDragging() const
{
	return _isDragging;
}

QColor XHSlider_spi::thumbColor() const
{
	return _thumb->color();
}

QColor XHSlider_spi::leftColor() const
{
	return _track->leftColor();
}

QColor XHSlider_spi::rightColor() const
{
	return _track->rightColor();
}

double XHSlider_spi::ratio() const
{
	return _ratio;
}

XThumb* XHSlider_spi::thumb()
{
	return _thumb;
}

XTrack* XHSlider_spi::track()
{
	return _track;
}


// spd
XHSlider_spd::XHSlider_spd(QWidget* parent)
	: QDoubleSpinBox(parent)
{
	QLineEdit* edit = this->lineEdit();
	edit->setVisible(false);
	edit->hide();

	_track = new X::XTrack_impl(this);
	_thumb = new X::XThumb_impl(this);
	animation = new QPropertyAnimation(this, "ratio", this);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(dynamic_cast<QWidget*>(_track));
	layout->setContentsMargins(QMargins(0, 0, 0, 0));
	setLayout(layout);

	connect(this, &QDoubleSpinBox::valueChanged, this, [this] {
		double ratio_dst =
			double(QDoubleSpinBox::value() - QDoubleSpinBox::minimum()) /
			double(QDoubleSpinBox::maximum() - QDoubleSpinBox::minimum());

		animation->setDuration(abs(ratio_dst - ratio()) * 800);
		animation->setEasingCurve(QEasingCurve::InOutCubic);
		animation->setStartValue(ratio());
		animation->setEndValue(ratio_dst);
		animation->start();
		});

	connect(this, &XHSlider_spd::ratioChanged, this, &XHSlider_spd::_moveThumbByValue);

	QTimer::singleShot(0, this, [this]() {
		_moveThumbByValue(
			double(QDoubleSpinBox::value() - QDoubleSpinBox::minimum()) /
			double(QDoubleSpinBox::maximum() - QDoubleSpinBox::minimum())
		);
		});
}

XHSlider_spd::~XHSlider_spd()
{
}

void XHSlider_spd::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

	QStyleOption opt;
	opt.initFrom(this);
	style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void XHSlider_spd::resizeEvent(QResizeEvent* event)
{
	emit setRatio(double(QDoubleSpinBox::value() - QDoubleSpinBox::minimum()) / double(QDoubleSpinBox::maximum() - QDoubleSpinBox::minimum()));
}

void XHSlider_spd::mousePressEvent(QMouseEvent* event)
{
	setIsDragging(true);
	QDoubleSpinBox::mousePressEvent(event);
	QPointF p_press = event->position();
	double x = p_press.x();
	double minValue = QDoubleSpinBox::minimum();
	double maxValue = QDoubleSpinBox::maximum();
	double thumb_w = dynamic_cast<QWidget*> (_thumb)->width();
	double ratio = (x - thumb_w / 2) /
		(static_cast<double>(QDoubleSpinBox::width()) - thumb_w);
	double newValue = ratio * (maxValue - minValue) + minValue;
	QDoubleSpinBox::setValue(newValue);

	event->accept();
}

void XHSlider_spd::mouseMoveEvent(QMouseEvent* event)
{
	QDoubleSpinBox::mouseMoveEvent(event);
	if (!isDragging()) {
		return;
	}
	QPointF p_move = event->position();
	double x = p_move.x();
	double minValue = QDoubleSpinBox::minimum();
	double maxValue = QDoubleSpinBox::maximum();
	double thumb_w = dynamic_cast<QWidget*> (_thumb)->width();
	double ratio = (x - thumb_w / 2) / 
		(static_cast<double>(QDoubleSpinBox::width()) - thumb_w);
	double newValue = ratio * (maxValue - minValue) + minValue;
	QDoubleSpinBox::setValue(newValue);

	event->accept();
}

void XHSlider_spd::mouseReleaseEvent(QMouseEvent* event)
{
	setIsDragging(false);
	QDoubleSpinBox::mouseReleaseEvent(event);

	event->accept();
}

void XHSlider_spd::_moveThumbByValue(double ratio)
{
	double currentValue = QDoubleSpinBox::value();
	double minValue = QDoubleSpinBox::minimum();
	double maxValue = QDoubleSpinBox::maximum();

	QWidget* wid = dynamic_cast<QWidget*>(_thumb);
	QRectF thumbRect = wid->geometry().toRectF();
	double x, y, w, h;
	thumbRect.getRect(&x, &y, &w, &h);

	double offsetX = ratio * (QDoubleSpinBox::width() - w);
	double offsetY = QDoubleSpinBox::height() / static_cast<double>(2);

	thumbRect.setRect(offsetX, offsetY - h / 2, w, h);
	wid->setGeometry(thumbRect.toRect());
	_track->setMiddle(ratio);

	layout()->setContentsMargins(w / 2, 0, w / 2, 0);
	
	update();
}

void XHSlider_spd::setTrackWidth(int width)
{
	_track->setWidth(width);
}

void XHSlider_spd::setThumbRadius(int radius)
{
	_thumb->setRadius(radius);
}

void XHSlider_spd::setLeftColor(QColor color)
{
	_track->setLeftColor(color);
}

void XHSlider_spd::setRightColor(QColor color)
{
	_track->setRightColor(color);
}

void XHSlider_spd::setThumb(XThumb* thumb)
{
	_thumb = thumb;
}

void XHSlider_spd::setTrack(XTrack* track)
{
	_track = track;
}

void XHSlider_spd::setIsDragging(bool dragging)
{
	if (_isDragging != dragging) {
		_isDragging = dragging;
		if (dragging) {
			emit startDrag();
		}
		else {
			emit endDrag();
		}
	}
}

void XHSlider_spd::setRatio(double ratio)
{
	if (_ratio != ratio) {
		_ratio = ratio;
		emit ratioChanged(ratio);
	}
}

int XHSlider_spd::trackWidth() const
{
	return _track->width();
}

int XHSlider_spd::thumbRadius() const
{
	return _thumb->radius();
}

bool XHSlider_spd::isDragging() const
{
	return _isDragging;
}

QColor XHSlider_spd::thumbColor() const
{
	return _thumb->color();
}

QColor XHSlider_spd::leftColor() const
{
	return _track->leftColor();
}

QColor XHSlider_spd::rightColor() const
{
	return _track->rightColor();
}

double XHSlider_spd::ratio() const
{
	return _ratio;
}

XThumb* XHSlider_spd::thumb()
{
	return _thumb;
}

XTrack* XHSlider_spd::track()
{
	return _track;
}
