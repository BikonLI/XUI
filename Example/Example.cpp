#include "Example.h"
#include <XPanel.h>
#include <XSlider.h>
#include <XSwitch.h>
#include <QTimer>
#include <XButton.h>
#include <XCheckBox.h>
#include <QLabel>
#include <QIcon>
#include <QLineEdit>
#include <QSpacerItem>
#include <XUILIB.h>
#include <XLicense.h>
#include <XListTile.h>
#include <QVBoxLayout>
#include <XComboBox.h>
#ifdef _DEBUG 
#pragma comment(lib, "XUId.lib")
#else
#pragma comment(lib, "XUI.lib")
#endif

Example::Example(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	connect(
		ui.pushButton,
		&XButton::clicked,
		showXUILicense
	);

	//new QWidget(ui.scrollArea);
	QVBoxLayout* layout = new QVBoxLayout;
	ui.scrollArea->widget()->setLayout(layout);

	auto listTile1 = CreateXListTile(
		"滑动条",
		"右侧的控件为一个滑动条，你可以通过这个滑动调去调整值为自喜欢的值",
		"50",
		":/xui/res/xui-1024.png",
		InputTypes::Slider_i
	);
	layout->addWidget(listTile1);
	dynamic_cast<XHSlider_spi*> (listTile1->inputWidget())->setValue(50);
	QObject::connect(
		dynamic_cast<XHSlider_spi*> (listTile1->inputWidget()),
		&XHSlider_spi::valueChanged,
		[this, listTile1](int value) {
			dynamic_cast<QLabel*> (listTile1->valueHint())->setText(QString::number(value));
		}
	);

	auto inner = CreateXListTile(
		"子条目",
		"这是一个下拉隐藏的控件，你可以点击上方的列表项来实现展开与关闭",
		"",
		"",
		InputTypes::Button
	);
	listTile1->setDropWidget(inner, 6, 10);
	QObject::connect(
		listTile1,
		&XListTile::clicked,
		[this, listTile1]() {
			listTile1->switchDropExpand();
		}
	);

	auto inner_inner = CreateXListTile(
		"子条目的子条目",
		"这是一个下拉隐藏的控件，你可以点击上方的列表项来实现展开与关闭",
		"",
		"",
		InputTypes::Button
	);
	inner->setDropWidget(inner_inner, 6, 10);
	QObject::connect(
		inner,
		&XListTile::clicked,
		[this, inner]() {
			inner->switchDropExpand();
		}
	);

	auto listTile2 = CreateXListTile(
		"按键",
		"右侧的控件为一个按键，你可以点击按键切换选中状态",
		"开",
		":/xui/res/xui-1024.png",
		InputTypes::Button
	);
	layout->addWidget(listTile2);
	dynamic_cast<XButton*> (listTile2->inputWidget())->setChecked(true);
	QObject::connect(
		dynamic_cast<XButton*> (listTile2->inputWidget()),
		&XButton::clicked,
		[this, listTile2](bool checked) {
			if (checked) {
				dynamic_cast<QLabel*> (listTile2->valueHint())->setText("开");
			}
			else {
				dynamic_cast<QLabel*> (listTile2->valueHint())->setText("关");
			}
		}
	);

	auto listTile2_inner = CreateXListTile(
		"按键",
		"右侧的控件为一个按键，你可以点击按键切换选中状态",
		"开",
		":/xui/res/xui-1024.png",
		InputTypes::Button
	);
	listTile2->setDropWidget(listTile2_inner, 6, 10);
	QObject::connect(
		listTile2,
		&XListTile::clicked,
		listTile2,
		&XListTile::switchDropExpand
	);


	auto listTile3 = CreateXListTile(
		"开关",
		"右侧控件为一个开关，你可以点击开关切换",
		"关",
		":/xui/res/xui-1024.png",
		InputTypes::Switch
	);
	layout->addWidget(listTile3);
	QObject::connect(
		dynamic_cast<XSwitch*> (listTile3->inputWidget()),
		&XSwitch::toggled,
		[this, listTile3](bool checked) {
			if (checked) {
				dynamic_cast<QLabel*> (listTile3->valueHint())->setText("开");
			}
			else {
				dynamic_cast<QLabel*> (listTile3->valueHint())->setText("关");
			}
		}
	);

	auto listTile4 = CreateXListTile(
		"勾选框",
		"右侧控件为一个勾选框，你可以让它在三个状态当中切换",
		"未勾选",
		":/xui/res/xui-1024.png",
		InputTypes::CheckBox
	);
	layout->addWidget(listTile4);
	dynamic_cast<XCheckBox*> (listTile4->inputWidget())->setTristate(true);
	QObject::connect(
		dynamic_cast<XCheckBox*> (listTile4->inputWidget()),
		&XCheckBox::checkStateChanged,
		[this, listTile4](Qt::CheckState state) {
			switch (state)
			{
			case Qt::Unchecked:
				dynamic_cast<QLabel*> (listTile4->valueHint())->setText("未勾选");
				break;
			case Qt::PartiallyChecked:
				dynamic_cast<QLabel*> (listTile4->valueHint())->setText("部分勾选");
				break;
			case Qt::Checked:
				dynamic_cast<QLabel*> (listTile4->valueHint())->setText("已勾选");
				break;
			}
		}
	);

	auto listTile5 = CreateXListTile(
		"选项框",
		"右侧控件为一个选项框，它可以让你在几个选项当中选择其中一个",
		"",
		"",
		InputTypes::ComboBox
	);
	layout->addWidget(listTile5);
	for (int i = 1; i <= 5; i++) {
		dynamic_cast<XComboBox*>(listTile5->inputWidget())->addItem(
			QString("选项 %1").arg(i)
		);
	}
	dynamic_cast<QLabel*> (listTile5->valueHint())->setText("选项 1");
	QObject::connect(
		dynamic_cast<XComboBox*> (listTile5->inputWidget()),
		&XComboBox::currentTextChanged,
		[this, listTile5](const QString& text) {
			dynamic_cast<QLabel*> (listTile5->valueHint())->setText(text);
		}
	);

	auto listTile6 = CreateXListTile(
		"文本输入框",
		"右侧控件为一个文本输入框，你可以在其中输入文字内容",
		"点击输入文字",
		":/xui/res/xui-1024.png",
		InputTypes::LineEdit
	);
	layout->addWidget(listTile6);

	auto listTile7 = CreateXListTile(
		"浮点数滑条",
		"滑动滑条可以获取一个浮点数",
		"0",
		":/xui/res/xui-1024.png",
		InputTypes::Slider_d
	);
	layout->addWidget(listTile7);
	dynamic_cast<XHSlider_spd*> (listTile7->inputWidget())->setMinimum(0.0);
	dynamic_cast<XHSlider_spd*> (listTile7->inputWidget())->setMaximum(1.0);
	dynamic_cast<XHSlider_spd*> (listTile7->inputWidget())->setSingleStep(0.5);
	connect(
		dynamic_cast<XHSlider_spd*> (listTile7->inputWidget()),
		&XHSlider_spd::valueChanged,
		[this, listTile7](double value) {
			dynamic_cast<QLabel*> (listTile7->valueHint())->setText(QString::number(value, 'f', 2));
		}
	);

	layout->addItem(
		new QSpacerItem(
			0, 0,
			QSizePolicy::Minimum,
			QSizePolicy::Expanding
		)
	);

	setWindowIcon(QIcon(":/xui/res/xui-1024.png"));
	setLayout(ui.verticalLayout);
	setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);

	QTimer::singleShot(0, this, [this]() {
		setMinimumWidth(ui.scrollArea->width() + 32);
		});
}

Example::~Example()
{

}

void Example::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

	painter.setPen(Qt::NoPen);
	painter.setBrush(BACKGROUND_COLOR);
	painter.drawRect(this->rect());
}

