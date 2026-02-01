#include "XTextField.h"
#include <QPainter>
#include <QPainterPath>

XTextField::XTextField(QWidget *parent)
	: QTextEdit(parent)
{
	setBorderRadius(8);
	setBorderWidth(0);

	setFrameStyle(QFrame::NoFrame);
	setAutoFillBackground(false);
	viewport()->setAutoFillBackground(false);

	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

XTextField::XTextField(const QString& text, QWidget* parent)
	: QTextEdit(text, parent)
{
	setBorderRadius(8);
	setBorderWidth(0);

	setFrameStyle(QFrame::NoFrame);
	setAutoFillBackground(false);
	viewport()->setAutoFillBackground(false);

	setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

XTextField::~XTextField()
{}

void XTextField::setBackgroundColor(const QColor& color)
{
	_backgroundColor = color;
	update();
}

void XTextField::setBorderColor(const QColor& color)
{
	_borderColor = color;
	update();
}

void XTextField::setBorderRadius(int radius)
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

	document()->setDocumentMargin(_borderRadius);
	update();
}

void XTextField::setBorderWidth(int width)
{
	_borderWidth = width;
}

QColor XTextField::backgroundColor() const
{
	return _backgroundColor;
}

QColor XTextField::borderColor() const
{
	return _borderColor;
}

int XTextField::borderRadius() const
{
	return _borderRadius;
}

int XTextField::borderWidth() const
{
	return _borderWidth;
}

void XTextField::paintEvent(QPaintEvent* event)
{
	QPainter painter(viewport());
	painter.setRenderHint(QPainter::Antialiasing, true);

	painter.setPen(Qt::NoPen);
	painter.setBrush(BACKGROUND_COLOR);
	painter.drawRect(this->rect());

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

	QTextEdit::paintEvent(event);
}
