#pragma once

#include <QPushButton>
#include <QVariantAnimation>
#include <QParallelAnimationGroup>
#include "xuilib_global.h"

class XSwitch : public QPushButton
{
	Q_OBJECT

public:
	XSwitch(QWidget* parent);
	~XSwitch();

	void setBackgroundColorChecked(const QColor& color);
	void setBackgroundColorUnChecked(const QColor& color);
	void setDuration(int ms);

	QColor backgroundColorChecked() const;
	QColor backgroundColorUnChecked() const;

protected:
	void paintEvent(QPaintEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;

private:
	QColor _backgroundColorChecked = CHECKED_COLOR;
	QColor _backgroundColorUnChecked = UNCHECKED_COLOR;
	QColor _handleColor = HIGHLIGHT_COLOR;
	QVariant _handleX;
	QVariant _backgroundColorAlpha;
	QVariantAnimation* _handleXAnimation = nullptr;
	QVariantAnimation* _backgroundColorAlphaAnimation = nullptr;
	QParallelAnimationGroup* _animationGroup = nullptr;
	bool _hasMove;
	bool _isCheck;
	int _counter;

	void paintBackground(QPainter& painter);
	void paintHandle(QPainter& painter);
	void switchToCheck();
	void switchToUncheck();
};

