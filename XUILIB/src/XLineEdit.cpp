#include "XLineEdit.h"
#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>

XLineEdit::XLineEdit(QWidget *parent)
	: QLineEdit(parent)
{
	setBorderRadius(4);
	setBorderWidth(2);

	setStyleSheet("QLineEdit { background: transparent; border: none; }");
	setTextMargins(8, 0, 8, 0);
}

XLineEdit::~XLineEdit()
{}

void XLineEdit::setBackgroundColor(const QColor& color)
{
	_backgroundColor = color;
	update();
}

void XLineEdit::setBorderColor(const QColor& color)
{
	_borderColor = color;
	update();
}

void XLineEdit::setBorderRadius(int radius)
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

void XLineEdit::setBorderWidth(int width)
{
	_borderWidth = width;
}

QColor XLineEdit::backgroundColor() const
{
	return _backgroundColor;
}

QColor XLineEdit::borderColor() const
{
	return _borderColor;
}

int XLineEdit::borderRadius() const
{
	return _borderRadius;
}

int XLineEdit::borderWidth() const
{
	return _borderWidth;
}

void XLineEdit::paintEvent(QPaintEvent* event)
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

	QLineEdit::paintEvent(event);
}
