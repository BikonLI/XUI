#include "XInkWell.h"
#include <QPainter>
#include <QPainterPath>

XInkWell::XInkWell(QWidget* parent)
	: XPanel(parent)
{
	connect(this, &XInkWell::triggered, this, &XInkWell::onRippleTriggered);
}

XInkWell::~XInkWell()
{
}

void XInkWell::setRippleColor(QColor color)
{
	if (_rippleColor != color) {
		_rippleColor = color;
		emit rippleColorChanged();
	}

	update();
}

void XInkWell::setDurationRatio(double ratio)
{
	_durationRatio = ratio;
}

QColor XInkWell::rippleColor() const
{
	return _rippleColor;
}

double XInkWell::durationRatio() const
{
	return _durationRatio;
}

void XInkWell::paintEvent(QPaintEvent* event)
{
	XPanel::paintEvent(event);

	if (!_animationGroups.size()) {
		return;
	}

	QPainter painter(this);
	painter.setRenderHints(QPainter::Antialiasing);

	QPainterPath clipPath;
	clipPath.addRoundedRect(this->rect(), XPanel::borderRadius(), XPanel::borderRadius());
	painter.setClipPath(clipPath);

	painter.setPen(Qt::NoPen);

	for (int i = 0; i < _animationGroups.size(); i++) {
		QColor	transColor = _transColors[i].second.value<QColor>();
		QPointF	rippleCenter = _rippleCenters[i].second.value<QPointF>();
		qreal	rippleRadius = _rippleRadiuses[i].second.value<qreal>();

		painter.setBrush(transColor);
		painter.drawEllipse(rippleCenter, rippleRadius, rippleRadius);
	}
}

void XInkWell::mousePressEvent(QMouseEvent* event)
{
	QPointF p = event->position();
	QPainterPath path;
	path.addRoundedRect(this->rect(), this->borderRadius(), this->borderRadius());
	if (path.contains(p)) {
		emit triggered(p.x(), p.y());
		XPanel::mousePressEvent(event);
		event->ignore();
	}
}

void XInkWell::mouseMoveEvent(QMouseEvent* event)
{
	if (_rippleCenters.size()) {
		_rippleCenters.back().second.setValue(event->position());
	}

	XPanel::mousePressEvent(event);
	event->ignore();
}

void XInkWell::onRippleTriggered(int x, int y)
{
	addRipple(x, y);
}

void XInkWell::addRipple(int x, int y)
{
	int currentId = animation_id++;
	// 创建动画
	int max_path = std::max(XPanel::width(), XPanel::height());
	QVariantAnimation* animation_radius = new QVariantAnimation(this);
	QVariantAnimation* animation_color = new QVariantAnimation(this);
	QParallelAnimationGroup* animationGroup = new QParallelAnimationGroup(this);
	animationGroup->addAnimation(animation_radius);
	animationGroup->addAnimation(animation_color);

	// 入队
	_transColors.push_back(std::pair(currentId, rippleColor()));
	_rippleCenters.push_back(std::pair(currentId, QPointF(x, y)));
	_rippleRadiuses.push_back(std::pair(currentId, 0));
	_animationGroups.push_back(std::pair(currentId, animationGroup));

	connect(animation_radius, &QVariantAnimation::valueChanged, this, [this, currentId](const QVariant& value) {
		for (auto& [id, r] : _rippleRadiuses) {
			if (id == currentId) {
				r = value;
				update();
				break;
			}
		}
		});
	connect(animation_color, &QVariantAnimation::valueChanged, this, [this, currentId](const QVariant& value) {
		for (auto& [id, c] : _transColors) {
			if (id == currentId) {
				c = value;
				update();
				break;
			}
		}
		});
	connect(animationGroup, &QParallelAnimationGroup::finished, this, [this, animationGroup]() {

		// 出队
		_transColors.erase(_transColors.begin());
		_rippleCenters.erase(_rippleCenters.begin());
		_rippleRadiuses.erase(_rippleRadiuses.begin());
		_animationGroups.front().second->deleteLater();
		_animationGroups.erase(_animationGroups.begin());

		update();
		});

	animation_radius->setDuration(max_path * durationRatio());
	animation_radius->setStartValue(0);
	animation_radius->setEndValue(max_path * 2);
	animation_radius->setEasingCurve(QEasingCurve::OutQuad);

	animation_color->setDuration(max_path * durationRatio());
	animation_color->setStartValue(rippleColor());
	QColor endColor = rippleColor().lighter(250);
	endColor.setAlpha(0);
	animation_color->setEndValue(endColor);
	animation_color->setEasingCurve(QEasingCurve::OutExpo);

	animationGroup->setCurrentTime(0);
	animationGroup->start();
}
