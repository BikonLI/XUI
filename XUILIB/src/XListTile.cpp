#include "XListTile.h"
#include "XButton.h"
#include "XSlider.h"
#include "XSwitch.h"
#include "XCheckBox.h"
#include "XComboBox.h"
#include "XLineEdit.h"
#include <QTimer>
#include <QSpacerItem>
#include <QVariantAnimation>
#include <QParallelAnimationGroup>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>

XListTile::XListTile(
	QWidget* parent,
	QWidget* background,
	QWidget* title,
	QWidget* desc,
	QWidget* valueHint,
	QWidget* icon,
	QWidget* input,
	QWidget* drop
) : QWidget(parent)
{

	setHeight(80);	// 默认高度80
	setSizePolicy(		// 横向扩展，纵向固定
		QSizePolicy::Expanding,
		QSizePolicy::Fixed
	);

	// layouts
	_rootLayout = new QHBoxLayout();
	_iconLayout = new QVBoxLayout();
	_textLayout = new QVBoxLayout();
	_titleLayout = new QVBoxLayout();
	_descLayout = new QVBoxLayout();
	_valueHintLayout = new QVBoxLayout();
	_inputWidgetLayout = new QVBoxLayout();
	_arrawLayout = new QVBoxLayout();
	_mainLayout = new QVBoxLayout(this);
	_dropLayout = new QHBoxLayout();

	setLayout(_mainLayout);
	_mainLayout->setContentsMargins(0, 0, 0, 0);
	_mainLayout->setSpacing(0);
	_mainLayout->addLayout(_rootLayout);
	_mainLayout->addLayout(_dropLayout);

	_rootLayout->setContentsMargins(16, 0, 16, 0);
	_dropLayout->setContentsMargins(0, 0, 0, 0);
	_rootLayout->setSpacing(8);

	_rootLayout->addLayout(_iconLayout);
	_iconLayout->setContentsMargins(0, 0, 0, 0);

	_rootLayout->addLayout(_textLayout);
	_rootLayout->addSpacing(16);
	_rootLayout->addLayout(_valueHintLayout);
	_valueHintLayout->setContentsMargins(8, 0, 8, 0);

	_rootLayout->addLayout(_inputWidgetLayout);
	_inputWidgetLayout->setContentsMargins(0, 0, 0, 0);
	_rootLayout->addLayout(_arrawLayout);

	_textLayout->setContentsMargins(8, 0, 0, 0);
	_textLayout->setSpacing(0);
	_titleLayout->setContentsMargins(0, 8, 0, 0);
	_descLayout->setContentsMargins(0, 0, 0, 8);
	_textLayout->addItem(new QSpacerItem(
		0, 0,
		QSizePolicy::Minimum,
		QSizePolicy::Expanding)
	);
	_textLayout->addLayout(_titleLayout);
	_textLayout->addLayout(_descLayout);
	_textLayout->addItem(new QSpacerItem(
		0, 0,
		QSizePolicy::Minimum,
		QSizePolicy::Expanding)
	);

	// drop animations
	_dropHeightAnimation = new QVariantAnimation(this);
	_arrowAngleAnimation = new QVariantAnimation(this);
	_dropExpandAnimation = new QParallelAnimationGroup(this);

	_dropExpandAnimation->addAnimation(_dropHeightAnimation);
	_dropExpandAnimation->addAnimation(_arrowAngleAnimation);
	setExpandDuration(300);

	connect(
		_dropHeightAnimation,
		&QVariantAnimation::valueChanged,
		this,
		[this](const QVariant& value) {
			_dropHeight_v = value;
			if (_dropWidget) {
				_dropWidget->setMinimumHeight(value.toInt());
				_dropWidget->setFixedHeight(value.toInt());
				int realSpacing = _selfDropSpacing *
					((double)(value.toInt()) / _dropWidget->sizeHint().height());

				this->setFixedHeight(
					_selfHeight + realSpacing + value.toInt()
				);
				this->setMinimumHeight(
					_selfHeight + realSpacing + value.toInt()
				);
				this->_mainLayout->setSpacing(realSpacing);
			}
		}
	);
	connect(
		_arrowAngleAnimation,
		&QVariantAnimation::valueChanged,
		this,
		[this](const QVariant& value) {
			_arrowAngle = value;
			setArrowAngle(value.toDouble());
		}
	);

	// setup widgets
	setBackgroundWidget(background);
	setTitle(title);
	setDescription(desc);
	setValueHint(valueHint);
	setIconWidget(icon);
	setInputWidget(input);
	setDropWidget(drop);
}

XListTile::~XListTile()
{
}

void XListTile::setBackgroundWidget(QWidget* background)
{
	if (this->_backgroundWidget) {
		this->_backgroundWidget->setParent(nullptr);
	}

	if (background) {
		background->setParent(this);
		_backgroundWidget = background;
		_backgroundWidget->setGeometry(this->rect());
		_backgroundWidget->lower();
	}
}

void XListTile::setTitle(QWidget* title)
{
	if (_titleLabel) {
		_titleLayout->removeWidget(_titleLabel);
	}

	if (title) {
		title->setParent(this);
		title->setAttribute(Qt::WA_TransparentForMouseEvents, true);
		_titleLabel = title;
		_titleLayout->addWidget(_titleLabel);
	}
}

void XListTile::setDescription(QWidget* desc)
{
	if (_descLabel) {
		_descLayout->removeWidget(_descLabel);
	}

	if (desc) {
		desc->setParent(this);
		desc->setAttribute(Qt::WA_TransparentForMouseEvents, true);
		_descLabel = desc;
		_descLayout->addWidget(_descLabel);
	}
}

void XListTile::setValueHint(QWidget* valueHint)
{
	if (_valueHintLabel) {
		_valueHintLayout->removeWidget(_valueHintLabel);
	}

	if (valueHint) {
		valueHint->setParent(this);
		valueHint->setAttribute(Qt::WA_TransparentForMouseEvents, true);
		_valueHintLabel = valueHint;
		_valueHintLayout->addWidget(_valueHintLabel);
	}
}

void XListTile::setIconWidget(QWidget* icon)
{
	if (this->_iconWidget) {
		_iconLayout->removeWidget(this->_iconWidget);
	}

	if (icon) {
		icon->setParent(this);
		icon->setAttribute(Qt::WA_TransparentForMouseEvents, true);
		_iconWidget = icon;
		_iconLayout->addWidget(_iconWidget);
	}
}

void XListTile::setInputWidget(QWidget* input)
{
	if (this->_inputWidget) {
		_inputWidgetLayout->removeWidget(this->_inputWidget);
	}
	if (input) {
		input->setParent(this);
		_inputWidget = input;
		_inputWidgetLayout->addWidget(_inputWidget);
	}
}

void XListTile::setDropWidget(QWidget* drop, int spacing, int leftMargin, int rightMargin)
{
	_dropWidget = drop;
	_selfDropSpacing = spacing;
	_dropLayout->setContentsMargins(leftMargin, 0, rightMargin, 0);
	if (_dropWidget) {

		_dropWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

		_setDropExpand(false);
		_dropWidget->installEventFilter(this);

		if (!_arrowWidget) {
			_arrowWidget = new XArrow(this);
			_arrawLayout->addWidget(_arrowWidget);
		}

	}
	else {

		if (_arrowWidget) {
			_arrawLayout->removeWidget(_arrowWidget);
			_arrowWidget->deleteLater();
			_arrowWidget = nullptr;
		}

		if (_dropWidget) {
			_dropLayout->removeWidget(_dropWidget);
			_dropWidget = nullptr;

		}
	}
}

void XListTile::setArrowAngle(double angle)
{
	if (_arrowWidget) {
		_arrowWidget->setAngle(angle);
	}
}

void XListTile::setExpandDuration(int msecs)
{
	_dropHeightAnimation->setDuration(msecs);
	_arrowAngleAnimation->setDuration(msecs);
}

void XListTile::setHeight(int height)
{
	_selfHeight = height;
	setFixedHeight(height);
}

void XListTile::setDropExpand(bool expand)
{
	setExpanded(expand);
	if (!_dropWidget) {
		return;
	}

	if (!expand) {
		_dropHeightAnimation->setStartValue(_dropHeight_v);
		_dropHeightAnimation->setEndValue(0);

		_arrowAngleAnimation->setStartValue(_arrowAngle);
		_arrowAngleAnimation->setEndValue(0);

		_dropHeightAnimation->setEasingCurve(QEasingCurve::InCubic);
		_arrowAngleAnimation->setEasingCurve(QEasingCurve::InCubic);
	}
	else {

		_dropHeightAnimation->setStartValue(_dropHeight_v);
		_dropHeightAnimation->setEndValue(_dropWidget->sizeHint().height());

		_arrowAngleAnimation->setStartValue(_arrowAngle);
		_arrowAngleAnimation->setEndValue(180);

		_dropHeightAnimation->setEasingCurve(QEasingCurve::OutCubic);
		_arrowAngleAnimation->setEasingCurve(QEasingCurve::OutCubic);
	}

	_dropExpandAnimation->start();
}

void XListTile::switchDropExpand()
{
	setDropExpand(!expanded());
}

void XListTile::setExpanded(bool expanded)
{
	if (_expanded != expanded) {
		_expanded = expanded;
		emit expandChanged(expanded);

		if (_dropWidget) {
			_dropWidget->setAttribute(
				Qt::WidgetAttribute::WA_TransparentForMouseEvents, !_expanded
			);
		}
	}
}

QWidget* XListTile::backgroundWidget() const
{
	return _backgroundWidget;
}

QWidget* XListTile::title() const
{
	return _titleLabel;
}

QWidget* XListTile::description() const
{
	return _descLabel;
}

QWidget* XListTile::valueHint() const
{
	return _valueHintLabel;
}

QWidget* XListTile::iconWidget() const
{
	return _iconWidget;
}

QWidget* XListTile::inputWidget() const
{
	return _inputWidget;
}

QWidget* XListTile::dropWidget() const
{
	return _dropWidget;
}

bool XListTile::expanded() const
{
	return _expanded;
}

bool XListTile::totallyExpanded() const
{
	return
		expanded() &&
		_dropExpandAnimation->state() != QAnimationGroup::Running;
}

void XListTile::resizeEvent(QResizeEvent* event)
{
	if (this->_backgroundWidget) {
		QRect erea = this->rect();
		erea.setHeight(_selfHeight);
		this->_backgroundWidget->setGeometry(erea);
	}
}

void XListTile::mousePressEvent(QMouseEvent* event)
{
	//if (!expanded()) {
	QPointF p = event->position();
	QPainterPath path;
	path.addRect(_backgroundWidget->rect());
	if (path.contains(p)) {
		emit pressed();
	}
	//}
	//else {
	//	emit pressed();
	//}
	event->accept();
}

void XListTile::mouseReleaseEvent(QMouseEvent* event)
{
	//if (!expanded()) {
	QPointF p = event->position();
	QPainterPath path;
	path.addRect(_backgroundWidget->rect());
	if (path.contains(p)) {
		emit released();
		emit clicked();
	}
	//}
	//else {
	//	emit released();
	//	emit clicked();
	//}
	event->accept();
}

QSize XListTile::sizeHint() const
{
	int heightNEX = _selfHeight;
	int heightEX = _selfHeight;
	if (_dropWidget) {
		heightEX += _selfDropSpacing;
		heightEX += _dropWidget->sizeHint().height();
	}

	return QSize(
		QWidget::height(),
		expanded() ? heightEX : heightNEX
	);
}

bool XListTile::eventFilter(QObject* watched, QEvent* event)
{
	if (event->type() == QEvent::Resize) {
		if (watched == _dropWidget) {

			if (totallyExpanded()) {

				this->setFixedHeight(
					_selfHeight + _selfDropSpacing + _dropWidget->height()
				);
				this->_mainLayout->setSpacing(_selfDropSpacing);
				_dropHeight_v = _dropWidget->height();
			}

		}
	}

	return QWidget::eventFilter(watched, event);
}

void XListTile::_setDropExpand(bool expand)
{
	setExpanded(expand);

	if (!_dropWidget) {
		return;
	}

	if (_dropWidget->parent() != this) {
		_dropWidget->setParent(this);
		_dropLayout->addWidget(_dropWidget);
	}

	_dropExpandAnimation->stop();
	if (!expand) {   // 非延伸状态下
		_dropWidget->setMinimumHeight(0);
		_dropWidget->setFixedHeight(0);
		//setFixedHeight(_selfHeight);
		_mainLayout->setSpacing(0);

		_dropHeight_v = 0;
		_arrowAngle = 0;
	}
	else {			// 延伸状态下
		_dropWidget->setMinimumHeight(_dropWidget->sizeHint().height());
		_dropWidget->setFixedHeight(_dropWidget->sizeHint().height());
		/*setFixedHeight(
			_selfHeight + _selfDropSpacing + _dropWidget->sizeHint().height()
		);*/
		_mainLayout->setSpacing(_selfDropSpacing);

		_dropHeight_v = _dropWidget->sizeHint().height();
		_arrowAngle = 180;
	}
}

XListTile::XArrow::XArrow(QWidget* parent)
	: QWidget(parent)
{
	int i = 0;
	setFixedSize(24, 24);
	setAngle(0.0);
	setAttribute(Qt::WA_TransparentForMouseEvents);
}

void XListTile::XArrow::setAngle(double angle)
{
	_angle = angle;
	update();
}

double XListTile::XArrow::angle() const
{
	return _angle.toDouble();
}

void XListTile::XArrow::paintEvent(QPaintEvent* event)
{
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing, true);

	QPen pen;
	pen.setColor(Qt::black);
	pen.setWidthF(2.0);
	pen.setCapStyle(Qt::RoundCap);
	pen.setJoinStyle(Qt::RoundJoin);
	p.setPen(pen);

	const QPointF center(width() / 2.0, height() / 2.0);
	p.translate(center);
	p.rotate(_angle.toDouble() + 45.0);
	const qreal len = qMin(width(), height()) * 0.3;
	p.drawLine(QPointF(0, 0), QPointF(-len, 0));
	p.drawLine(QPointF(0, 0), QPointF(0, -len));
}

bool XListTile::XEventFilter::eventFilter(QObject* watched, QEvent* event)
{
	if (event->type() == QEvent::Wheel) {
		if (dynamic_cast<QAbstractSpinBox*>(watched)) {
			event->ignore();
			return true;
		}

		if (dynamic_cast<QComboBox*>(watched)) {
			event->ignore();
			return true;
		}
	}
	return QObject::eventFilter(watched, event);
}

void SetXListTile(
	XListTile* listTile,
	const QString& title,
	const QString& description,
	const QString& valueHint,
	const QString& iconUri,
	InputTypes inputType
)
{
	XInkWell* background = new XInkWell(nullptr);
	QLabel* titleLabel = new QLabel(title);
	QLabel* descLabel = new QLabel(description);
	QLabel* valueHintLabel = new QLabel(valueHint);

	if (!iconUri.isEmpty()) {
		QLabel* icon = new QLabel;
		QIcon qicon(iconUri);

		icon->setPixmap(qicon.pixmap(42, 42));
		icon->setMargin(0);
		icon->setMaximumWidth(42);

		listTile->setIconWidget(icon);
	}

	QFont font = titleLabel->font();
	font.setPointSizeF(11);
	titleLabel->setFont(font);
	titleLabel->setText(title);
	titleLabel->setMargin(0);
	titleLabel->setSizePolicy({ QSizePolicy::Expanding, QSizePolicy::Preferred });

	descLabel->setWordWrap(true);
	font = descLabel->font();
	font.setPointSizeF(8.5);
	descLabel->setFont(font);
	descLabel->setText(description);
	descLabel->setMargin(0);

	font = valueHintLabel->font();
	font.setPointSizeF(11);
	valueHintLabel->setFont(font);
	valueHintLabel->setText(valueHint);
	valueHintLabel->setMargin(0);

	QWidget* inputWidget = nullptr;
	switch (inputType)
	{
	case InputTypes::Button:
		inputWidget = new XButton("切换");
		dynamic_cast<XButton*>(inputWidget)->setCheckable(true);
		dynamic_cast<XButton*>(inputWidget)->setFixedWidth(96);
		dynamic_cast<XButton*>(inputWidget)->setFixedHeight(40);
		break;
	case InputTypes::Slider_i:
		inputWidget = new XHSlider_spi(nullptr);
		dynamic_cast<XHSlider_spi*>(inputWidget)->setFixedWidth(256);
		dynamic_cast<XHSlider_spi*>(inputWidget)->setFixedHeight(64);
		valueHintLabel->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
		valueHintLabel->setMargin(0);
		inputWidget->installEventFilter(new XListTile::XEventFilter(inputWidget));
		break;
	case InputTypes::Slider_d:
		inputWidget = new XHSlider_spd(nullptr);
		dynamic_cast<XHSlider_spd*>(inputWidget)->setFixedWidth(256);
		dynamic_cast<XHSlider_spd*>(inputWidget)->setFixedHeight(64);
		valueHintLabel->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
		valueHintLabel->setMargin(0);
		inputWidget->installEventFilter(new XListTile::XEventFilter(inputWidget));
		break;
	case InputTypes::CheckBox:
		inputWidget = new XCheckBox(nullptr);
		dynamic_cast<XCheckBox*>(inputWidget)->setFixedWidth(32);
		dynamic_cast<XCheckBox*>(inputWidget)->setFixedHeight(32);
		break;
	case InputTypes::Switch:
		inputWidget = new XSwitch(nullptr);
		dynamic_cast<XSwitch*>(inputWidget)->setCheckable(true);
		dynamic_cast<XSwitch*>(inputWidget)->setFixedWidth(40);
		dynamic_cast<XSwitch*>(inputWidget)->setFixedHeight(24);
		break;
	case InputTypes::LineEdit:
		inputWidget = new XLineEdit(nullptr);
		dynamic_cast<XLineEdit*>(inputWidget)->setFixedWidth(160);
		dynamic_cast<XLineEdit*>(inputWidget)->setFixedHeight(40);
		dynamic_cast<XLineEdit*>(inputWidget)->setPlaceholderText(valueHint);
		break;
	case InputTypes::ComboBox:
		inputWidget = new XComboBox(nullptr);
		if (!valueHint.isEmpty()) dynamic_cast<XComboBox*>(inputWidget)->addItem(valueHint);
		dynamic_cast<XComboBox*>(inputWidget)->setFixedWidth(96);
		dynamic_cast<XComboBox*>(inputWidget)->setFixedHeight(40);
		inputWidget->installEventFilter(new XListTile::XEventFilter(inputWidget));
		break;
	case InputTypes::SpinBox_i:
		break;
	case InputTypes::None:
		break;
	default:
		break;
	}

	listTile->setBackgroundWidget(background);
	listTile->setTitle(titleLabel);
	listTile->setDescription(descLabel);
	listTile->setValueHint(valueHintLabel);
	listTile->setInputWidget(inputWidget);
}

XListTile* CreateXListTile(
	const QString& title,
	const QString& description,
	const QString& valueHint,
	const QString& iconUri,
	InputTypes inputType,
	QWidget* parent
)
{
	XListTile* listTile = new XListTile(parent);
	SetXListTile(
		listTile,
		title,
		description,
		valueHint,
		iconUri,
		inputType
	);
	return listTile;
}

