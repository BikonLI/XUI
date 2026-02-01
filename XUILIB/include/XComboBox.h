#pragma once

#include <QComboBox>
#include "xuilib_global.h"

class QVariantAnimation;
class QParallelAnimationGroup;
class XComboBox : public QComboBox
	// 一个全是妥协的控件
{
	class XArrow;
	Q_OBJECT

public:
	XComboBox(QWidget* parent);
	~XComboBox();

	void setBackgroundColor(const QColor& color);
	void setBorderColor(const QColor& color);
	void setBorderRadius(int radius);
	void setBorderWidth(int width);
	void setDuration(int msec);
	void setArrowX(double x);

	QColor backgroundColor() const;
	QColor borderColor() const;
	int borderRadius() const;
	int borderWidth() const;

	void showPopup() override;
	void hidePopup() override;

protected:
	void paintEvent(QPaintEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	QColor _backgroundColor = CONTENT_BACKGROUND_COLOR;
	QColor _borderColor = CHECKED_COLOR;
	int _borderRadius = 64;
	int _borderWidth = 4;
	double _arrowX = 0.75;
	XArrow* _arrowWidget = nullptr;

	QVariant _popupHeight;
	QVariant _arrowAngle;
	QVariantAnimation* _popupAnimation = nullptr;
	QVariantAnimation* _arrowAnimation = nullptr;
	QParallelAnimationGroup* _popupAnimationGroup = nullptr;

	class XArrow : public QWidget
	{
	public:
		XArrow(QWidget* parent);

		void setAngle(double angle);
		double angle() const;

	private:
		QVariant _angle;

		void paintEvent(QPaintEvent* event) override;
	};
};

