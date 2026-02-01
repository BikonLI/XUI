#pragma once

#include <QWidget>
#include "xuilib_global.h"

class XPanel : public QWidget
{
	Q_OBJECT

public:
	XPanel(QWidget* parent);
	~XPanel();
	void setBackgroundColor(const QColor& color);
	void setBorderColor(const QColor& color);
	void setBorderRadius(int radius);
	void setBorderWidth(int width);

	QColor backgroundColor() const;
	QColor borderColor() const;
	int borderRadius() const;
	int borderWidth() const;

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	QColor _backgroundColor = CONTENT_BACKGROUND_COLOR;
	QColor _borderColor = CONTENT_BACKGROUND_COLOR;
	int _borderRadius = 64;
	int _borderWidth = 4;
};

