#pragma once

#include <QLineEdit>
#include "xuilib_global.h"

class XLineEdit  : public QLineEdit
{
	Q_OBJECT

public:
	XLineEdit(QWidget *parent);
	~XLineEdit();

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
	QColor _borderColor = CHECKED_COLOR;
	int _borderRadius = 64;
	int _borderWidth = 4;
};

