#pragma once

#include <QWidget>
#include <QSpinBox>
#include <QSlider>
#include <QPushButton>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <atomic>
#include "XHSlider.h"

class XVSlider_spi : public QSpinBox
{
	Q_OBJECT;
	Q_PROPERTY(
		bool isDragging
		READ isDragging
		WRITE setIsDragging
		NOTIFY startDrag
		NOTIFY endDrag
	);
	Q_PROPERTY(
		double ratio
		READ ratio
		WRITE setRatio
		NOTIFY ratioChanged
	);

public:
	XVSlider_spi(QWidget* parent);
	~XVSlider_spi();

	// 设置轨道与球的大小
	void setTrackWidth(int width);
	void setThumbRadius(int radius);

	// 设置轨道左边颜色与右边颜色
	void setLeftColor(QColor color);
	void setRightColor(QColor color);

	// 设置球与轨道
	void setThumb(XThumb* thumb);
	void setTrack(XTrack* track);
	void setIsDragging(bool dragging);
	void setRatio(double ratio);

	int trackWidth() const;
	int thumbRadius() const;
	bool isDragging() const;
	QColor thumbColor() const;
	QColor leftColor() const;
	QColor rightColor() const;
	double ratio() const;
	XThumb* thumb();
	XTrack* track();

signals:
	void startDrag();
	void endDrag();
	void ratioChanged(double ratio);

protected:
	void paintEvent(QPaintEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;


private:
	XThumb* _thumb;
	XTrack* _track;
	void _moveThumbByValue(double ratio);
	QPropertyAnimation* animation;
	std::atomic_bool _isDragging = false;
	double _ratio = 0.0;
};

namespace X {

	class XVThumb_impl : public QWidget, public XThumb
	{
		Q_OBJECT;
		Q_PROPERTY(
			double selectRadius
			READ selectRadius
			WRITE setSelectRadius
			NOTIFY selectRadiusChanged
		);

	public:

		XVThumb_impl(QWidget* parent) : QWidget(parent), XThumb() {
			animation_on = new QPropertyAnimation(this, "selectRadius", this);
			animation_on->setDuration(250);
			animation_on->setEasingCurve(QEasingCurve::InCubic);

			animation_off = new QPropertyAnimation(this, "selectRadius", this);
			animation_off->setDuration(500);
			animation_off->setEasingCurve(QEasingCurve::OutCubic);

			connect(dynamic_cast<XVSlider_spi*>(parent), &XVSlider_spi::startDrag, this, [this]() {
				animation_off->stop();
				animation_on->setStartValue(selectRadius() < radius() ? radius() : selectRadius());
				animation_on->setEndValue(_selectRadiusRation * radius());
				animation_on->start();
				});
			connect(dynamic_cast<XVSlider_spi*>(parent), &XVSlider_spi::endDrag, this, [this]() {
				animation_on->stop();
				animation_off->setStartValue(selectRadius() > radius() ? selectRadius() : radius());
				animation_off->setEndValue(radius());
				animation_off->start();
				});

			setRadius(8);
		}

		void setRadius(int radius) override {
			XThumb::setRadius(radius);

			QRect geo = QWidget::geometry();
			geo.setWidth(2 * _selectRadiusRation * radius);
			geo.setHeight(2 * _selectRadiusRation * radius);
			QWidget::setGeometry(geo);

			_selectRadius = radius;
		}

		void paintEvent(QPaintEvent* event) override {
			QPainter painter(this);
			painter.setRenderHint(QPainter::Antialiasing);
			painter.setPen(Qt::NoPen);

			if (selectRadius() > radius()) {
				QColor color = XThumb::color().lighter(300);
				color.setAlpha(64);
				painter.setBrush(color);
				QPointF center = QWidget::rect().toRectF().center();
				painter.drawEllipse(center, qreal(selectRadius()), qreal(selectRadius()));
			}

			painter.setBrush(XThumb::color());
			painter.drawEllipse(QWidget::rect().center(), radius(), radius());
		}

		double selectRadius() const {
			return _selectRadius;
		}

		void setSelectRadius(double radius) {
			if (_selectRadius != radius) {
				_selectRadius = radius;
				emit selectRadiusChanged(radius);
			}
			update();
		}

	signals:
		void selectRadiusChanged(double radius);

	private:
		const double _selectRadiusRation = 3.2;
		double _selectRadius = 0;
		QPropertyAnimation* animation_on, * animation_off;

	};
	class XVTrack_impl : public QWidget, public XTrack
	{
		Q_OBJECT

	public:

		XVTrack_impl(QWidget* parent) : QWidget(parent), XTrack() {
			XTrack::setWidth(4);
		}

		void paintEvent(QPaintEvent* event) override {
			QPainter painter(this);
			painter.setRenderHint(QPainter::Antialiasing);
			painter.setPen(Qt::NoPen);
			painter.setBrush(XTrack::rightColor());

			QPainterPath path;
			QRectF rect = this->rect();
			qreal x, y, w, h;
			rect.getRect(&x, &y, &w, &h);
			rect.setRect(x + w / 2 - (double)XTrack::width() / 2, y, XTrack::width(), h * middle());
			qreal r = qreal(XTrack::width()) / 2;
			path.addRoundedRect(rect, r, r);
			painter.drawPath(path);

			QPainterPath rightPath;
			rect.setRect(
				x + w / 2 - (double)XTrack::width() / 2,
				y + h * middle(), XTrack::width(),
				h * (1.0 - middle())
			);
			rightPath.addRoundedRect(rect, r, r);
			painter.setBrush(XTrack::leftColor());
			painter.drawPath(rightPath);
		}
	};
}

