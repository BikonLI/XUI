#include "XPanel.h"
#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>
#include <QTimer>

XPanel::XPanel(QWidget* parent)
	: QWidget(parent)
{
	//QTimer::singleShot(1, [this] {
	//	setBorderRadius(-1);
	//	setBorderWidth(0);
	//	});

	setBorderRadius(8);
	setBorderWidth(2);
}

XPanel::~XPanel()
{
}

void XPanel::setBackgroundColor(const QColor& color)
{
	_backgroundColor = color;
	update();
}

void XPanel::setBorderColor(const QColor& color)
{
	_borderColor = color;
	update();
}

void XPanel::setBorderRadius(int radius)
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

void XPanel::setBorderWidth(int width)
{
	_borderWidth = width;
}

QColor XPanel::backgroundColor() const
{
	return _backgroundColor;
}

QColor XPanel::borderColor() const
{
	return _borderColor;
}

int XPanel::borderRadius() const
{
	return _borderRadius;
}

int XPanel::borderWidth() const
{
	return _borderWidth;
}

void XPanel::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHints(
		QPainter::Antialiasing |
		QPainter::TextAntialiasing |
		QPainter::SmoothPixmapTransform
	);

	painter.setRenderHint(QPainter::Antialiasing, true);
	QStyleOption opt;
	opt.initFrom(this);
	style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);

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
}

