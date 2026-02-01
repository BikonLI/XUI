#pragma once

#include <QWidget>

class QLabel;
class QPushButton;
class QScrollArea;
class QTextEdit;

enum class License
{
	MIT,
	Apache2,
	GPLv3,
	BSD3,
	LGPLv3,
	Unlicense
};

class XLicense : public QWidget
{
	Q_OBJECT

public:
	XLicense(
		const QString& icon,			// 图标uri
		const QString& title,			// 窗口名称
		const QString& softwareName,	// 软件名称
		const QString& author,			// 作者
		const QString& date,			// 发布日期
		const QString& licenseText,		// 许可证文本
		QWidget* parent = nullptr
	);
	~XLicense();

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	QLabel* m_iconLabel;
	QLabel* m_titleLabel;
	QLabel* m_authorLabel;
	QLabel* m_dateLabel;
	QScrollArea* m_scrollArea;
	QTextEdit* m_licenseText;
	QPushButton* m_closeBtn;
};

XLicense* showLicense(
	const QString& softwareName,
	const QString& author,
	const QString& date,
	const QString& icon = "",
	License licenseType = License::MIT,
	const QString& licenseText = ""
);

void showXUILicense();


const char mit_license[] =
"MIT License\n"
"\n"
"Copyright (c) 2026 X00000002\n"
"\n"
"Software Name: X00000001\n"
"Release Date: X00000003\n"
"\n"
"Permission is hereby granted, free of charge, to any person obtaining a copy\n"
"of this software and associated documentation files (the \"Software\"), to deal\n"
"in the Software without restriction, including without limitation the rights\n"
"to use, copy, modify, merge, publish, distribute, sublicense, and/or sell\n"
"copies of the Software, and to permit persons to whom the Software is\n"
"furnished to do so, subject to the following conditions:\n"
"\n"
"The above copyright notice and this permission notice shall be included in all\n"
"copies or substantial portions of the Software.\n"
"\n"
"THE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR\n"
"IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,\n"
"FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE\n"
"AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER\n"
"LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,\n"
"OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE\n"
"SOFTWARE.\n";


const char apache2_license[] =
"Apache License\n"
"Version 2.0, January 2004\n"
"http://www.apache.org/licenses/\n"
"\n"
"Copyright (c) 2026 X00000002\n"
"\n"
"Software Name: X00000001\n"
"Release Date: X00000003\n"
"\n"
"Licensed under the Apache License, Version 2.0 (the \"License\");\n"
"you may not use this file except in compliance with the License.\n"
"You may obtain a copy of the License at\n"
"\n"
"    http://www.apache.org/licenses/LICENSE-2.0\n"
"\n"
"Unless required by applicable law or agreed to in writing, software\n"
"distributed under the License is distributed on an \"AS IS\" BASIS,\n"
"WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n"
"See the License for the specific language governing permissions and\n"
"limitations under the License.\n";


const char gplv3_license[] =
"GNU GENERAL PUBLIC LICENSE\n"
"Version 3, 29 June 2007\n"
"http://www.gnu.org/licenses/\n"
"\n"
"Copyright (c) 2026 X00000002\n"
"\n"
"Software Name: X00000001\n"
"Release Date: X00000003\n"
"\n"
"This program is free software: you can redistribute it and/or modify\n"
"it under the terms of the GNU General Public License as published by\n"
"the Free Software Foundation, either version 3 of the License, or\n"
"(at your option) any later version.\n"
"\n"
"This program is distributed in the hope that it will be useful,\n"
"but WITHOUT ANY WARRANTY; without even the implied warranty of\n"
"MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n"
"GNU General Public License for more details.\n"
"\n"
"You should have received a copy of the GNU General Public License\n"
"along with this program.  If not, see <http://www.gnu.org/licenses/>.\n";


const char bsd3_license[] =
"BSD 3-Clause License\n"
"\n"
"Copyright (c) 2026 X00000002\n"
"All rights reserved.\n"
"\n"
"Software Name: X00000001\n"
"Release Date: X00000003\n"
"\n"
"Redistribution and use in source and binary forms, with or without\n"
"modification, are permitted provided that the following conditions are met:\n"
"\n"
"1. Redistributions of source code must retain the above copyright notice, this\n"
"   list of conditions and the following disclaimer.\n"
"\n"
"2. Redistributions in binary form must reproduce the above copyright notice,\n"
"   this list of conditions and the following disclaimer in the documentation\n"
"   and/or other materials provided with the distribution.\n"
"\n"
"3. Neither the name of the copyright holder nor the names of its\n"
"   contributors may be used to endorse or promote products derived from\n"
"   this software without specific prior written permission.\n"
"\n"
"THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS \"AS IS\"\n"
"AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE\n"
"IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE\n"
"DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE\n"
"FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL\n"
"DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR\n"
"SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER\n"
"CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,\n"
"OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE\n"
"OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.\n";


const char lgplv3_license[] =
"GNU LESSER GENERAL PUBLIC LICENSE\n"
"Version 3, 29 June 2007\n"
"http://www.gnu.org/licenses/\n"
"\n"
"Copyright (c) 2026 X00000002\n"
"\n"
"Software Name: X00000001\n"
"Release Date: X00000003\n"
"\n"
"This library is free software; you can redistribute it and/or modify it under\n"
"the terms of the GNU Lesser General Public License as published by the Free\n"
"Software Foundation; either version 3 of the License, or (at your option) any\n"
"later version.\n"
"\n"
"This library is distributed in the hope that it will be useful, but WITHOUT ANY\n"
"WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR\n"
"A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details.\n"
"\n"
"You should have received a copy of the GNU Lesser General Public License along\n"
"with this library. If not, see <http://www.gnu.org/licenses/>.\n";

