#pragma once

#include "XInkWell.h"
#include "xuilib_global.h"
#include <QPushButton>
#include <QVBoxLayout>


class XButton : public QPushButton
{
	Q_OBJECT

public:
	XButton(QWidget* parent);
	XButton(const QString& text, QWidget* parent = nullptr);
	~XButton();

	void setBackgroundColor(const QColor& color);
	void setCheckedColor(const QColor& color);
	void setBorderColor(const QColor& color);
	void setBorderWidth(int width);
	void setBorderRadius(int radius);
	void setRippleDurationRatio(double ratio);
	void setColorTransitionDuration(int ms);

	QColor backgroundColor() const;
	QColor checkedColor() const;
	QColor borderColor() const;
	int borderWidth() const;
	int borderRadius() const;
	double rippleDurationRatio() const;
	int colorTransitionDuration() const;

protected:
	void paintEvent(QPaintEvent* event) override;
	//void mouseReleaseEvent(QMouseEvent* event) override;

private:
	XInkWell* _inkWell = nullptr;
	QVBoxLayout* _layout = nullptr;
	QColor _checkedColor = CHECKED_COLOR;
	QColor _normalColor = UNCHECKED_COLOR;
	QColor _borderColor = CHECKED_COLOR;
	QVariant _currentColor;

	int _colorTransitionDuration = 150; // ms
	QVariantAnimation* _colorAnimation = nullptr;

	void initInkWell();
	void colorTrans();
};
