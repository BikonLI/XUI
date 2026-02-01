#pragma once

#include "XPanel.h"
#include <vector>
#include <QWidget>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>

class XInkWell : public XPanel
{
	Q_OBJECT;
	Q_PROPERTY(
		QColor rippleColor
		READ rippleColor
		WRITE setRippleColor
		NOTIFY rippleColorChanged
	);

public:
	XInkWell(QWidget* parent);
	~XInkWell();

	void setRippleColor(QColor color);
	void setDurationRatio(double ratio); // 按照控件 宽度 * 比率 设置动画时长

	QColor rippleColor() const;
	double durationRatio() const;

signals:
	void triggered(int x = -1, int y = -1);
	void rippleColorChanged();

protected:
	void paintEvent(QPaintEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	virtual void onRippleTriggered(int x, int y);

private:
	uint32_t animation_id = 0;
	std::vector<std::pair<int, QVariant>> _transColors;
	std::vector<std::pair<int, QVariant>> _rippleCenters;
	std::vector<std::pair<int, QVariant>> _rippleRadiuses;
	std::vector<std::pair<int, QParallelAnimationGroup*>> _animationGroups;
	void addRipple(int x, int y);

	QColor _rippleColor = QColor(255, 255, 255, 100);
	double _durationRatio = 5.0;
};
