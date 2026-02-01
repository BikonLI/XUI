#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(XUILIB_LIB)
#  define XUILIB_EXPORT Q_DECL_EXPORT
# else
#  define XUILIB_EXPORT Q_DECL_IMPORT
# endif
#else
# define XUILIB_EXPORT
#endif

//// 默认配色体系
//#define UNCHECKED_COLOR QColor(157, 204, 235)				// 未选中颜色
//#define CHECKED_COLOR QColor(0, 122, 204)					// 选中颜色
//#define CONTENT_BACKGROUND_COLOR QColor(204, 227, 255)		// 内容背景颜色
//#define BACKGROUND_COLOR QColor(242, 242, 249)				// 背景颜色
//#define HIGHLIGHT_COLOR QColor(255, 255, 255)				// 高光颜色

 //默认配色体系
#define UNCHECKED_COLOR QColor(157, 204, 235)				// 未选中颜色
#define CHECKED_COLOR QColor(0, 122, 204)					// 选中颜色
#define CONTENT_BACKGROUND_COLOR QColor(204, 227, 255)		// 内容背景颜色
#define BACKGROUND_COLOR QColor(242, 242, 249)				// 背景颜色
#define HIGHLIGHT_COLOR QColor(255, 255, 255)				// 高光颜色
