#include "XLicense.h"
#include "xuilib_global.h"
#include "XTextField.h"
#include "XButton.h"
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QPainter>
#include <string>

static std::string replaceMagicNumbers(
	const std::string& licenseTemplate,
	const std::string& softwareName,
	const std::string& author,
	const std::string& releaseDate
) {
	std::string result = licenseTemplate;

	// 替换 X00000001 -> softwareName
	size_t pos = 0;
	while ((pos = result.find("X00000001", pos)) != std::string::npos) {
		result.replace(pos, 9, softwareName);
		pos += softwareName.length();
	}

	// 替换 X00000002 -> author
	pos = 0;
	while ((pos = result.find("X00000002", pos)) != std::string::npos) {
		result.replace(pos, 9, author);
		pos += author.length();
	}

	// 替换 X00000003 -> releaseDate
	pos = 0;
	while ((pos = result.find("X00000003", pos)) != std::string::npos) {
		result.replace(pos, 9, releaseDate);
		pos += releaseDate.length();
	}

	return result;
}

XLicense::XLicense(
	const QString& icon,
	const QString& title,
	const QString& softwareName,
	const QString& author,
	const QString& date,
	const QString& licenseText,
	QWidget* parent
)
	: QWidget(parent), m_iconLabel(nullptr)
{
	QVBoxLayout* mainLayout = new QVBoxLayout(this);
	QHBoxLayout* headerLayout = new QHBoxLayout;
	QHBoxLayout* btnLayout = new QHBoxLayout;

	setWindowTitle(title);
	
	if (!icon.isEmpty()) {
		setWindowIcon(QIcon(icon));
		m_iconLabel = new QLabel(this);
		QPixmap iconPix(icon);
		m_iconLabel->setPixmap(
			iconPix.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation)
		);
		headerLayout->addWidget(m_iconLabel);
	}

	QVBoxLayout* infoLayout = new QVBoxLayout;
	m_titleLabel = new QLabel(QString("<b>%1</b>").arg(softwareName), this);
	infoLayout->addWidget(m_titleLabel);
	QFont font = m_titleLabel->font();
	font.setPointSizeF(11);
	m_titleLabel->setFont(font);

	m_authorLabel = new QLabel(QString("作者: %1").arg(author), this);
	font = m_authorLabel->font();
	font.setPointSizeF(8.5);
	m_authorLabel->setFont(font);
	infoLayout->addWidget(m_authorLabel);

	m_dateLabel = new QLabel(QString("发行日期: %1").arg(date), this);
	font = m_authorLabel->font();
	font.setPointSizeF(8.5);
	m_dateLabel->setFont(font);
	infoLayout->addWidget(m_dateLabel);

	headerLayout->addSpacing(10);
	headerLayout->addLayout(infoLayout);
	headerLayout->addItem(
		new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum)
	);
	mainLayout->addLayout(headerLayout);

	mainLayout->addSpacing(10);

	m_licenseText = new XTextField(this);
	m_licenseText->setReadOnly(true);
	m_licenseText->setPlainText(licenseText);

	m_scrollArea = new QScrollArea(this);
	m_scrollArea->setWidget(m_licenseText);
	m_scrollArea->setWidgetResizable(true);
	mainLayout->addWidget(m_scrollArea);

	m_closeBtn = new XButton("关闭", this);
	m_closeBtn->setFixedSize({ 96, 40 });
	connect(m_closeBtn, &XButton::clicked, this, &XButton::close);
	
	btnLayout->addItem(
		new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum)
	);
	btnLayout->addWidget(m_closeBtn);
	mainLayout->addLayout(btnLayout);

	setLayout(mainLayout);
	resize(600, 500);
}

XLicense::~XLicense()
{
}

void XLicense::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	painter.setRenderHint(QPainter::Antialiasing, true);

	painter.setPen(Qt::NoPen);
	painter.setBrush(BACKGROUND_COLOR);
	painter.drawRect(this->rect());
}

XLicense* showLicense(
	const QString& softwareName,	// 1
	const QString& author,			// 2
	const QString& date,			// 3
	const QString& icon,
	License licenseType,
	const QString& licenseText
)
{
	std::string licenseTextStd;
	std::string softwareNameStd = softwareName.toLocal8Bit().toStdString();
	std::string authorStd = author.toLocal8Bit().toStdString();
	std::string dateStd = date.toLocal8Bit().toStdString();
	switch (licenseType)
	{
	case License::MIT:
		licenseTextStd = replaceMagicNumbers(
			mit_license,
			softwareNameStd,
			authorStd,
			dateStd
		);
		break;
	case License::Apache2:
		licenseTextStd = replaceMagicNumbers(
			apache2_license,
			softwareNameStd,
			authorStd,
			dateStd
		);
		break;
	case License::GPLv3:
		licenseTextStd = replaceMagicNumbers(
			gplv3_license,
			softwareNameStd,
			authorStd,
			dateStd
		);
		break;
	case License::BSD3:
		licenseTextStd = replaceMagicNumbers(
			bsd3_license,
			softwareNameStd,
			authorStd,
			dateStd
		);
		break;
	case License::LGPLv3:
		licenseTextStd = replaceMagicNumbers(
			lgplv3_license,
			softwareNameStd,
			authorStd,
			dateStd
		);
		break;
	case License::Unlicense:
		licenseTextStd = licenseText.toLocal8Bit().toStdString();
		break;
	default:
		licenseTextStd = licenseText.toLocal8Bit().toStdString();
		break;
	}

	XLicense* licenseWindow = new XLicense(
		icon,
		"软件许可证",
		softwareName,
		author,
		date,
		QString::fromLocal8Bit(licenseTextStd.c_str())
	);
	licenseWindow->show();

	return licenseWindow;
}

void showXUILicense()
{
	Q_INIT_RESOURCE(XUIResqrc);
	static XLicense* licenseWindow = nullptr;
	if (licenseWindow) {
		licenseWindow->show();
		return;
	}
	else {
		licenseWindow = showLicense(
			"XUILIB",
			"@华中梦特娇",
			"2026-01-01",
			":/xui/res/xui-1024.png",
			License::MIT
		);
	}
}
