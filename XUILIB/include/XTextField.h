#pragma once

#include <QTextEdit>
#include "xuilib_global.h"

class XTextField  : public QTextEdit
{
	Q_OBJECT

public:
	XTextField(QWidget *parent = nullptr);
	XTextField(const QString& text, QWidget* parent = nullptr);
	~XTextField();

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

