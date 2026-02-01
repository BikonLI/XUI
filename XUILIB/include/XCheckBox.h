#pragma once

#include <QWidget>
#include <QCheckBox>
#include <QPaintEvent>
#include <QPainter>
#include <QVariantAnimation>
#include <QParallelAnimationGroup>
#include <QSequentialAnimationGroup>
#include "xuilib_global.h"

class XCheckBox : public QCheckBox
{
	Q_OBJECT

public:
	XCheckBox(QWidget* parent);
	~XCheckBox();

	void setColor(const QColor& color);
	void setCheckMarkColor(const QColor& color);
	void setBorderWidth(int width);
	void setCheckBoxWidth(int width);
	void setAnimationDuration(int duration_ms);

	QColor color() const;
	QColor checkMarkColor() const;
	int borderWidth() const;
	int checkBoxWidth() const;

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	void paintBorder(QPainter& painter);
	void paintInner(QPainter& painter);
	void paintCheckMark(QPainter& painter);
	void paintNone(QPainter& painter);
	void paintMask(QPainter& painter);

	void paintText(QPainter& painter);

	void boxRect();

	void startAnimation(Qt::CheckState state);
	void finalState(Qt::CheckState state);

	QRectF _boxRect;
	QColor _maskColor = CHECKED_COLOR;
	QColor _checkMarkColor = HIGHLIGHT_COLOR;
	int _borderWidth = 2;
	int _checkBoxWidth = 16;

	QVariant _opacityOfInner = 0;
	QVariant _widthOfMask = 0;
	QVariantAnimation* _innerAnimation = nullptr;
	QVariantAnimation* _maskAnimation = nullptr;
	QSequentialAnimationGroup* _animationGroup = nullptr;

	QColor _maskShowColor = QColor(0, 112, 204, 255);
	QColor _checkShowColor = QColor(255, 255, 255, 255);
	QColor _noneShowColor = QColor(255, 255, 255, 255);

	void _setMaskShow(bool show);
	void _setCheckShow(bool show);
	void _setNoneShow(bool show);

	QMetaObject::Connection conn1;
	QMetaObject::Connection conn2;
	QMetaObject::Connection conn3;
	QMetaObject::Connection conn4;
	QMetaObject::Connection conn5;
};

