#pragma once

#include <QWidget>

enum class InputTypes
{
	Button,
	Slider_i,
	Slider_d,
	CheckBox,
	Switch,
	LineEdit,
	ComboBox,
	SpinBox_i,
	SpinBox_d,
	None
};

class QVariantAnimation;
class QParallelAnimationGroup;
class QHBoxLayout;
class QVBoxLayout;
class XListTile : public QWidget
{
	class XArrow;
	friend void SetXListTile(
		XListTile* listTile,
		const QString& title,
		const QString& description,
		const QString& valueHint,
		const QString& iconUri,
		InputTypes inputType
	);

	Q_OBJECT

public:
	XListTile(
		QWidget* parent = nullptr,			// 父控件
		QWidget* background = nullptr,		// 背景控件
		QWidget* title = nullptr,			// 标题
		QWidget* desc = nullptr,			// 描述
		QWidget* valueHint = nullptr,		// 输入值
		QWidget* icon = nullptr,			// 左侧图标
		QWidget* input = nullptr,			// 输入控件
		QWidget* drop = nullptr				// 下拉隐藏控件
	);
	~XListTile();

public:
	void setBackgroundWidget(QWidget* background);
	void setTitle(QWidget* title);
	void setDescription(QWidget* desc);
	void setValueHint(QWidget* valueHint);
	void setIconWidget(QWidget* icon);
	void setInputWidget(QWidget* input);
	void setDropWidget(
		QWidget* drop, 
		int spacing = 0, 
		int leftMargin = 0, 
		int rightMargin = 0
	);

	void setArrowAngle(double angle);
	void setExpandDuration(int msecs);
	void setHeight(int height);	// 设置高度需要调用此函数
	void setDropExpand(bool expand);
	void switchDropExpand();
	void setExpanded(bool expanded);

	QWidget* backgroundWidget() const;
	QWidget* title() const;
	QWidget* description() const;
	QWidget* valueHint() const;
	QWidget* iconWidget() const;
	QWidget* inputWidget() const;
	QWidget* dropWidget() const;
	bool expanded() const;
	bool totallyExpanded() const; // 如果完全展开，则子控件可以自己调整高度

	QSize sizeHint() const override;

signals:
	void clicked();
	void pressed();
	void released();
	void expandChanged(bool expanded);

protected:
	QWidget* _backgroundWidget;
	QWidget* _iconWidget;
	QWidget* _inputWidget;
	QWidget* _dropWidget;
	QWidget* _titleLabel;
	QWidget* _descLabel;
	QWidget* _valueHintLabel;
	XArrow* _arrowWidget;

	QHBoxLayout* _rootLayout;
	QVBoxLayout* _iconLayout;
	QVBoxLayout* _textLayout;
	QVBoxLayout* _titleLayout;
	QVBoxLayout* _descLayout;
	QVBoxLayout* _valueHintLayout;
	QVBoxLayout* _inputWidgetLayout;
	QVBoxLayout* _arrawLayout;

	QVBoxLayout* _mainLayout;
	QHBoxLayout* _dropLayout;

	void resizeEvent(QResizeEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;
	virtual void _setDropExpand(bool expand);	// 仅状态，无动画
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	QVariantAnimation* _dropHeightAnimation;
	QVariantAnimation* _arrowAngleAnimation;
	QParallelAnimationGroup* _dropExpandAnimation;

	QVariant _dropHeight_v;
	QVariant _arrowAngle;
	bool _expanded = false;

	int _selfHeight;
	int _selfDropSpacing;

private:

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

	class XEventFilter : public QObject
	{
	public:
		XEventFilter(QObject* parent = nullptr) {}
		bool eventFilter(QObject* watched, QEvent* event) override;
	};
};


void SetXListTile(
	XListTile* listTile,
	const QString& title,
	const QString& description,
	const QString& valueHint,
	const QString& iconUri = "",
	InputTypes inputType = InputTypes::None
);

XListTile* CreateXListTile(
	const QString& title,
	const QString& description,
	const QString& valueHint,
	const QString& iconUri = "",
	InputTypes inputType = InputTypes::None,
	QWidget* parent = nullptr
);
