#include "XVSlider.h"
#include <QPainter>
#include <QStyleOption>
#include <QLineEdit>
#include <QPushButton>
#include <QBoxLayout>
#include <QMouseEvent>
#include <QTimer>

XVSlider_spi::XVSlider_spi(QWidget* parent)
{
	QLineEdit* edit = this->lineEdit();
	edit->setVisible(false);
	edit->hide();

	_track = new X::XVTrack_impl(this);
	_thumb = new X::XVThumb_impl(this);
	animation = new QPropertyAnimation(this, "ratio", this);

	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->addWidget(dynamic_cast<QWidget*>(_track));
	layout->setContentsMargins(QMargins(0, 0, 0, 0));
	setLayout(layout);

	connect(this, &QSpinBox::valueChanged, this, [this] {
		double ratio_dst = 1.0 -
			double(QSpinBox::value() - QSpinBox::minimum()) /
			double(QSpinBox::maximum() - QSpinBox::minimum());

		animation->setDuration(abs(ratio_dst - ratio()) * 800);
		animation->setEasingCurve(QEasingCurve::InOutCubic);
		animation->setStartValue(ratio());
		animation->setEndValue(ratio_dst);
		animation->start();
		});

	connect(this, &XVSlider_spi::ratioChanged, this, &XVSlider_spi::_moveThumbByValue);

	QTimer::singleShot(0, this, [this]() {
		_moveThumbByValue(
			1.0 - double(QSpinBox::value() - QSpinBox::minimum()) /
			double(QSpinBox::maximum() - QSpinBox::minimum())
		);
		});
}

XVSlider_spi::~XVSlider_spi()
{
}

void XVSlider_spi::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

	QStyleOption opt;
	opt.initFrom(this);
	style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void XVSlider_spi::resizeEvent(QResizeEvent* event)
{
	double ratio = 1.0 -
		double(QSpinBox::value() - QSpinBox::minimum()) /
		double(QSpinBox::maximum() - QSpinBox::minimum());
	emit setRatio(ratio);
}

void XVSlider_spi::mousePressEvent(QMouseEvent* event)
{
	setIsDragging(true);
	QSpinBox::mousePressEvent(event);
	QPoint p_press = event->pos();
	int x = p_press.y();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();
	int thumb_h = dynamic_cast<QWidget*> (_thumb)->height();
	double ratio = 1.0 - double(x - thumb_h / 2) / double(QSpinBox::height() - thumb_h);
	int newValue = int(ratio * (maxValue - minValue)) + minValue;
	QSpinBox::setValue(newValue);

	event->accept();
}

void XVSlider_spi::mouseMoveEvent(QMouseEvent* event)
{
	QSpinBox::mouseMoveEvent(event);
	if (!isDragging()) {
		return;
	}
	QPoint p_move = event->pos();
	int y = p_move.y();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();
	int thumb_h = dynamic_cast<QWidget*> (_thumb)->height();
	double ratio = 1.0 - double(y - thumb_h / 2) / double(QSpinBox::height() - thumb_h);
	int newValue = int(ratio * (maxValue - minValue)) + minValue;
	QSpinBox::setValue(newValue);

	event->accept();
}

void XVSlider_spi::mouseReleaseEvent(QMouseEvent* event)
{
	setIsDragging(false);
	QSpinBox::mouseReleaseEvent(event);	

	event->accept();
}

void XVSlider_spi::_moveThumbByValue(double ratio)
{
	int currentValue = QSpinBox::value();
	int minValue = QSpinBox::minimum();
	int maxValue = QSpinBox::maximum();

	QWidget* wid = dynamic_cast<QWidget*>(_thumb);
	QRect thumbRect = wid->geometry();
	int x, y, w, h;
	thumbRect.getRect(&x, &y, &w, &h);

	int offsetX = int(QSpinBox::width() / 2);
	int offsetY = int(ratio * (QSpinBox::height() - h));

	thumbRect.setRect(offsetX - w / 2, offsetY, w, h);
	wid->setGeometry(thumbRect);
	_track->setMiddle(ratio);

	layout()->setContentsMargins(0, h / 2, 0, h / 2);

	update();
}

void XVSlider_spi::setTrackWidth(int width)
{
	_track->setWidth(width);
}

void XVSlider_spi::setThumbRadius(int radius)
{
	_thumb->setRadius(radius);
}

void XVSlider_spi::setLeftColor(QColor color)
{
	_track->setLeftColor(color);
}

void XVSlider_spi::setRightColor(QColor color)
{
	_track->setRightColor(color);
}

void XVSlider_spi::setThumb(XThumb* thumb)
{
	_thumb = thumb;
}

void XVSlider_spi::setTrack(XTrack* track)
{
	_track = track;
}

void XVSlider_spi::setIsDragging(bool dragging)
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

void XVSlider_spi::setRatio(double ratio)
{
	if (_ratio != ratio) {
		_ratio = ratio;
		emit ratioChanged(ratio);
	}
}

int XVSlider_spi::trackWidth() const
{
	return _track->width();
}

int XVSlider_spi::thumbRadius() const
{
	return _thumb->radius();
}

bool XVSlider_spi::isDragging() const
{
	return _isDragging;
}

QColor XVSlider_spi::thumbColor() const
{
	return _thumb->color();
}

QColor XVSlider_spi::leftColor() const
{
	return _track->leftColor();
}

QColor XVSlider_spi::rightColor() const
{
	return _track->rightColor();
}

double XVSlider_spi::ratio() const
{
	return _ratio;
}

XThumb* XVSlider_spi::thumb()
{
	return _thumb;
}

XTrack* XVSlider_spi::track()
{
	return _track;
}
