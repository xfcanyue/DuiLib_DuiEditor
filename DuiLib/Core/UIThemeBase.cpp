#include "StdAfx.h"

namespace DuiLib {

// Built-in theme shared SVG source table. Each name carries the "inner::" prefix.
struct TBuiltinSvgSource
{
	LPCTSTR pszName;
	LPCTSTR pszContent;
};

static const TBuiltinSvgSource kBuiltinSvgSources[] =
{
	{ _T("inner::images/button/circle.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"48px\" height=\"48px\" viewBox=\"0 0 48 48\"><circle cx=\"24\" cy=\"24\" r=\"24\" fill=\"#000000\"/><circle cx=\"24\" cy=\"24\" r=\"23.5\" fill=\"none\" stroke=\"#FFFFFF\" stroke-opacity=\"0\" stroke-width=\"1\"/></svg>") },
	{ _T("inner::images/button/rect.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"48px\" height=\"48px\" viewBox=\"0 0 48 48\"><rect x=\"0\" y=\"0\" width=\"48\" height=\"48\" fill=\"#000000\"/><rect x=\"0.5\" y=\"0.5\" width=\"47\" height=\"47\" fill=\"none\" stroke=\"#FFFFFF\" stroke-opacity=\"0\" stroke-width=\"1\"/></svg>") },
	{ _T("inner::images/checkbox/check_off.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 选项未选中形状：16x16 直角空心方框，颜色由 fillcolor 覆盖 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\">   <path fill-rule=\"evenodd\" fill=\"#000000\"         d=\"M1,1 H15 V15 H1 Z M3,3 H13 V13 H3 Z\"/> </svg>") },
	{ _T("inner::images/checkbox/check_on.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 选项选中形状：16x16 直角空心方框 + 实心对勾，颜色由 fillcolor 覆盖 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\">   <path fill-rule=\"evenodd\" fill=\"#000000\"         d=\"M1,1 H15 V15 H1 Z M3,3 H13 V13 H3 Z\"/>   <!-- 勾：笔画约 2.3px，左段 45°，右段约 48° -->   <path fill=\"#000000\"         d=\"M4.12,8.51 L7.03,11.36 L11.87,5.96 L10.63,4.85 L6.96,8.96 L5.19,7.35 Z\"/> </svg>") },
	{ _T("inner::images/checkbox/radio_off.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill-rule=\"evenodd\" fill=\"#000000\" d=\"M8,1 A7,7 0 1,0 8,15 A7,7 0 1,0 8,1 Z M8,3 A5,5 0 1,1 8,13 A5,5 0 1,1 8,3 Z\"/></svg>") },
	{ _T("inner::images/checkbox/radio_on.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill-rule=\"evenodd\" fill=\"#000000\" d=\"M8,1 A7,7 0 1,0 8,15 A7,7 0 1,0 8,1 Z M8,3 A5,5 0 1,1 8,13 A5,5 0 1,1 8,3 Z\"/><circle cx=\"8\" cy=\"8\" r=\"3\" fill=\"#000000\"/></svg>") },
	{ _T("inner::images/checkbox/square_off.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill-rule=\"evenodd\" fill=\"#000000\" d=\"M1,1 H15 V15 H1 Z M3,3 H13 V13 H3 Z\"/></svg>") },
	{ _T("inner::images/checkbox/square_on.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill-rule=\"evenodd\" fill=\"#000000\" d=\"M1,1 H15 V15 H1 Z M3,3 H13 V13 H3 Z\"/><rect x=\"5\" y=\"5\" width=\"6\" height=\"6\" fill=\"#000000\"/></svg>") },
	{ _T("inner::images/checkbox/switch_oval_off.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"32px\" height=\"16px\" viewBox=\"0 0 32 16\"><rect x=\"0\" y=\"0\" width=\"32\" height=\"16\" rx=\"8\" ry=\"8\" fill=\"#000000\"/><circle cx=\"8\" cy=\"8\" r=\"3\" fill=\"none\" stroke=\"#000000\" stroke-width=\"6\"/></svg>") },
	{ _T("inner::images/checkbox/switch_oval_on.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"32px\" height=\"16px\" viewBox=\"0 0 32 16\"><rect x=\"0\" y=\"0\" width=\"32\" height=\"16\" rx=\"8\" ry=\"8\" fill=\"#000000\"/><circle cx=\"24\" cy=\"8\" r=\"3\" fill=\"none\" stroke=\"#000000\" stroke-width=\"6\"/></svg>") },
	{ _T("inner::images/checkbox/switch_square_off.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"32px\" height=\"16px\" viewBox=\"0 0 32 16\"><rect x=\"0\" y=\"0\" width=\"32\" height=\"16\" rx=\"2\" ry=\"2\" fill=\"#000000\"/><path d=\"M8,2 L8,14\" fill=\"none\" stroke=\"#000000\" stroke-width=\"12\" stroke-linecap=\"butt\"/></svg>") },
	{ _T("inner::images/checkbox/switch_square_on.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"32px\" height=\"16px\" viewBox=\"0 0 32 16\"><rect x=\"0\" y=\"0\" width=\"32\" height=\"16\" rx=\"2\" ry=\"2\" fill=\"#000000\"/><path d=\"M24,2 L24,14\" fill=\"none\" stroke=\"#000000\" stroke-width=\"12\" stroke-linecap=\"butt\"/></svg>") },
	{ _T("inner::images/combo/arrow_chevron.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill=\"#000000\" d=\"M4.2,5.5 L8,9.3 L11.8,5.5 L13.4,7.1 L8,12.5 L2.6,7.1 Z\"/></svg>") },
	{ _T("inner::images/combo/arrow_triangle.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg class=\"icon\" width=\"16px\" height=\"16.00px\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\"><path d=\"M512 757.5l-421.2-491h842.4z\" fill=\"#333333\" /></svg>") },
	{ _T("inner::images/grid/sort_down.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg class=\"icon\" width=\"16px\" height=\"16.00px\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\"><path d=\"M512 757.5l-421.2-491h842.4z\" fill=\"#333333\" /></svg>") },
	{ _T("inner::images/grid/sort_enable.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><path fill=\"#000000\" d=\"M8,2 L11.5,6.5 L4.5,6.5 Z\"/><path fill=\"#000000\" d=\"M8,14 L4.5,9.5 L11.5,9.5 Z\"/></svg>") },
	{ _T("inner::images/grid/sort_up.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg class=\"icon\" width=\"16px\" height=\"16.00px\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\"><path d=\"M512 266.5l421.2 491H90.8z\" fill=\"#333333\" /></svg>") },
	{ _T("inner::images/icon/add.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"8\" y1=\"3\" x2=\"8\" y2=\"13\"/><line x1=\"3\" y1=\"8\" x2=\"13\" y2=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/back.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"10,3 5,8 10,13\"/></g></svg>") },
	{ _T("inner::images/icon/back_solid.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M10,3 L5,8 L10,13 Z\"/></g></svg>") },
	{ _T("inner::images/icon/calendar.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect x=\"3\" y=\"4\" width=\"10\" height=\"9\"/><line x1=\"3\" y1=\"7\" x2=\"13\" y2=\"7\"/><line x1=\"6\" y1=\"2\" x2=\"6\" y2=\"4\"/><line x1=\"10\" y1=\"2\" x2=\"10\" y2=\"4\"/></g></svg>") },
	{ _T("inner::images/icon/cancel.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"4\" y1=\"4\" x2=\"12\" y2=\"12\"/><line x1=\"12\" y1=\"4\" x2=\"4\" y2=\"12\"/></g></svg>") },
	{ _T("inner::images/icon/clear.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,11 L10,5 L13,8 L9,12 H6 Z\"/><line x1=\"4\" y1=\"12\" x2=\"12\" y2=\"12\"/></g></svg>") },
	{ _T("inner::images/icon/clock.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"8\" cy=\"8\" r=\"5.5\"/><polyline points=\"8,4.5 8,8 11,9.5\"/></g></svg>") },
	{ _T("inner::images/icon/close.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"4\" y1=\"4\" x2=\"12\" y2=\"12\"/><line x1=\"12\" y1=\"4\" x2=\"4\" y2=\"12\"/></g></svg>") },
	{ _T("inner::images/icon/copy.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect x=\"3\" y=\"3\" width=\"7\" height=\"9\"/><rect x=\"6.5\" y=\"5.5\" width=\"7\" height=\"9\"/></g></svg>") },
	{ _T("inner::images/icon/cut.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"5\" cy=\"11\" r=\"1.6\"/><circle cx=\"11\" cy=\"11\" r=\"1.6\"/><line x1=\"6.2\" y1=\"9.8\" x2=\"11\" y2=\"3\"/><line x1=\"9.8\" y1=\"9.8\" x2=\"5\" y2=\"3\"/></g></svg>") },
	{ _T("inner::images/icon/delete.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"4,5 12,5\"/><path d=\"M6,5 V3.5 H10 V5\"/><path d=\"M5,5 L5.7,13.5 H10.3 L11,5\"/></g></svg>") },
	{ _T("inner::images/icon/down.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"3,6 8,11 13,6\"/></g></svg>") },
	{ _T("inner::images/icon/down_solid.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M8,13 L3,6.5 L13,6.5 Z\"/></g></svg>") },
	{ _T("inner::images/icon/download.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M8,2 V9\"/><polyline points=\"5,6 8,9 11,6\"/><path d=\"M3,11 V13 H13 V11\"/></g></svg>") },
	{ _T("inner::images/icon/duilib.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\">   <path fill=\"#0775EB\" d=\"M6.26,0.69          C6.69,0.61 7.18,0.69 7.64,0.69          C8.11,0.69 8.63,0.61 9.03,0.69          C9.43,0.77 9.88,0.86 10.05,1.17          C10.22,1.48 10.05,2.09 10.05,2.56          C10.05,3.02 10.05,3.48 10.05,3.95          C10.05,4.41 10.05,4.87 10.05,5.33          C10.05,5.80 10.05,6.26 10.05,6.72          C10.05,7.19 10.12,7.68 10.05,8.11          C9.98,8.54 9.85,8.98 9.62,9.32          C9.39,9.66 9.05,10.02 8.66,10.18          C8.28,10.34 7.73,10.36 7.32,10.28          C6.90,10.20 6.43,9.99 6.17,9.70          C5.90,9.40 5.79,8.92 5.72,8.49          C5.65,8.06 5.60,7.51 5.74,7.11          C5.88,6.72 6.23,6.36 6.58,6.13          C6.92,5.89 7.44,5.89 7.80,5.72          C8.15,5.55 8.56,5.44 8.70,5.11          C8.83,4.78 8.84,4.00 8.60,3.76          C8.36,3.52 7.70,3.61 7.26,3.64          C6.83,3.67 6.39,3.77 6.00,3.95          C5.62,4.13 5.27,4.42 4.97,4.72          C4.67,5.02 4.40,5.38 4.20,5.75          C3.99,6.11 3.81,6.51 3.72,6.94          C3.63,7.36 3.62,7.85 3.64,8.29          C3.66,8.74 3.72,9.19 3.85,9.59          C3.98,10.00 4.18,10.40 4.43,10.74          C4.68,11.08 5.00,11.36 5.33,11.62          C5.66,11.89 6.01,12.18 6.40,12.34          C6.79,12.50 7.25,12.57 7.69,12.59          C8.12,12.60 8.60,12.55 9.01,12.43          C9.42,12.30 9.81,12.10 10.16,11.85          C10.51,11.60 10.83,11.28 11.10,10.94          C11.38,10.61 11.61,10.23 11.79,9.83          C11.96,9.44 12.07,9.03 12.13,8.59          C12.19,8.15 12.13,7.66 12.13,7.20          C12.13,6.74 12.13,6.27 12.13,5.81          C12.13,5.35 12.13,4.89 12.13,4.42          C12.13,3.96 12.13,3.50 12.13,3.03          C12.13,2.57 12.04,2.04 12.13,1.65          C12.22,1.25 12.35,0.85 12.67,0.69          C12.99,0.53 13.66,0.61 14.06,0.69          C14.46,0.77 14.91,0.85 15.08,1.16          C15.26,1.47 15.08,2.09 15.08,2.55          C15.08,3.01 15.08,3.47 15.08,3.94          C15.08,4.40 15.08,4.86 15.08,5.33          C15.08,5.79 15.08,6.25 15.08,6.71          C15.08,7.18 15.11,7.65 15.08,8.10          C15.06,8.56 15.01,9.00 14.94,9.43          C14.87,9.86 14.79,10.29 14.65,10.70          C14.50,11.10 14.30,11.49 14.07,11.85          C13.85,12.21 13.57,12.55 13.29,12.87          C13.02,13.19 12.74,13.49 12.41,13.77          C12.09,14.05 11.73,14.33 11.36,14.55          C10.99,14.77 10.60,14.96 10.19,15.08          C9.78,15.21 9.35,15.28 8.90,15.31          C8.45,15.35 7.97,15.32 7.51,15.31          C7.05,15.31 6.56,15.37 6.13,15.29          C5.70,15.20 5.32,15.01 4.94,14.82          C4.55,14.63 4.17,14.40 3.83,14.15          C3.49,13.89 3.19,13.58 2.88,13.28          C2.57,12.99 2.23,12.71 1.98,12.37          C1.72,12.03 1.52,11.63 1.35,11.24          C1.19,10.84 1.07,10.43 1.00,10.00          C0.92,9.57 0.93,9.10 0.92,8.64          C0.90,8.19 0.88,7.70 0.92,7.26          C0.95,6.81 1.04,6.38 1.13,5.95          C1.21,5.53 1.27,5.09 1.43,4.69          C1.59,4.30 1.84,3.92 2.10,3.58          C2.35,3.24 2.66,2.93 2.96,2.63          C3.27,2.34 3.59,2.05 3.94,1.80          C4.29,1.55 4.66,1.31 5.05,1.13          C5.44,0.94 5.82,0.76 6.26,0.69          Z\"/> </svg>") },
	{ _T("inner::images/icon/edit.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,13 L3.8,10 L10.5,3.3 L12.7,5.5 L6,12.2 Z\"/></g></svg>") },
	{ _T("inner::images/icon/export.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M8,9 V2\"/><polyline points=\"5,5 8,2 11,5\"/><path d=\"M3,11 V13 H13 V11\"/></g></svg>") },
	{ _T("inner::images/icon/file.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,2 H9 L12,5 V14 H4 Z\"/><polyline points=\"9,2 9,5 12,5\"/></g></svg>") },
	{ _T("inner::images/icon/first.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><rect x=\"3.5\" y=\"4\" width=\"1.5\" height=\"8\"/><path d=\"M11,4 L6,8 L11,12 Z\"/></g></svg>") },
	{ _T("inner::images/icon/forward.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"6,3 11,8 6,13\"/></g></svg>") },
	{ _T("inner::images/icon/forward_solid.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M6,3 L11,8 L6,13 Z\"/></g></svg>") },
	{ _T("inner::images/icon/fullscreen.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"3,6 3,3 6,3\"/><polyline points=\"10,3 13,3 13,6\"/><polyline points=\"13,10 13,13 10,13\"/><polyline points=\"6,13 3,13 3,10\"/></g></svg>") },
	{ _T("inner::images/icon/heart.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M8,13 C3,9 2.5,6 4.4,4.4 C6,3 8,4.2 8,5.5 C8,4.2 10,3 11.6,4.4 C13.5,6 13,9 8,13 Z\"/></g></svg>") },
	{ _T("inner::images/icon/help.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"8\" cy=\"8\" r=\"5.5\"/><path d=\"M6.2,6.3 a1.8,1.8 0 1 1 2.6,1.7 c-0.5,0.3 -0.8,0.6 -0.8,1.3\"/><circle cx=\"8\" cy=\"11.3\" r=\"0.5\"/></g></svg>") },
	{ _T("inner::images/icon/home.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M2.5,8 L8,2.5 L13.5,8\"/><path d=\"M4.5,7 V13 H11.5 V7\"/></g></svg>") },
	{ _T("inner::images/icon/import.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M8,2 V9\"/><polyline points=\"5,6 8,9 11,6\"/><path d=\"M3,11 V13 H13 V11\"/></g></svg>") },
	{ _T("inner::images/icon/info.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"8\" cy=\"8\" r=\"5.5\"/><line x1=\"8\" y1=\"7\" x2=\"8\" y2=\"11\"/><circle cx=\"8\" cy=\"4.8\" r=\"0.5\"/></g></svg>") },
	{ _T("inner::images/icon/last.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M5,4 L10,8 L5,12 Z\"/><rect x=\"11\" y=\"4\" width=\"1.5\" height=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/loop.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,6 H11 A2,2 0 0 1 11,10 H6\"/><polyline points=\"6,4 4,6 6,8\"/><polyline points=\"9,12 11,10 9,8\"/></g></svg>") },
	{ _T("inner::images/icon/maximize.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect x=\"3\" y=\"3\" width=\"10\" height=\"10\"/></g></svg>") },
	{ _T("inner::images/icon/menu.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"3\" y1=\"5\" x2=\"13\" y2=\"5\"/><line x1=\"3\" y1=\"8\" x2=\"13\" y2=\"8\"/><line x1=\"3\" y1=\"11\" x2=\"13\" y2=\"11\"/></g></svg>") },
	{ _T("inner::images/icon/message.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,3 H13 V11 H7 L4,14 V11 H3 Z\"/></g></svg>") },
	{ _T("inner::images/icon/minimize.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"3\" y1=\"8\" x2=\"13\" y2=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/more.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"4\" cy=\"8\" r=\"0.9\"/><circle cx=\"8\" cy=\"8\" r=\"0.9\"/><circle cx=\"12\" cy=\"8\" r=\"0.9\"/></g></svg>") },
	{ _T("inner::images/icon/mute.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,6 H6 L9,3 V13 L6,10 H3 Z\"/><line x1=\"11\" y1=\"6\" x2=\"14\" y2=\"10\"/><line x1=\"14\" y1=\"6\" x2=\"11\" y2=\"10\"/></g></svg>") },
	{ _T("inner::images/icon/new.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,2 H9 L12,5 V14 H4 Z\"/><polyline points=\"9,2 9,5 12,5\"/><line x1=\"8\" y1=\"8\" x2=\"8\" y2=\"12\"/><line x1=\"6\" y1=\"10\" x2=\"10\" y2=\"10\"/></g></svg>") },
	{ _T("inner::images/icon/next.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M5,4 L10,8 L5,12 Z\"/><rect x=\"11\" y=\"4\" width=\"1.5\" height=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/next_track.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M5,4 L10,8 L5,12 Z\"/><rect x=\"11\" y=\"4\" width=\"1.5\" height=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/notification.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M5,11 V7 A3,3 0 0 1 11,7 V11 L12,12 H4 Z\"/><line x1=\"8\" y1=\"12\" x2=\"8\" y2=\"13.5\"/></g></svg>") },
	{ _T("inner::images/icon/ok.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"3.5,8 6.5,11 12.5,4.5\"/></g></svg>") },
	{ _T("inner::images/icon/open.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M2,4.5 H6 L7.5,6 H14 V12.5 H2 Z\"/></g></svg>") },
	{ _T("inner::images/icon/paste.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect x=\"3\" y=\"4\" width=\"10\" height=\"10\" rx=\"1\"/><rect x=\"6\" y=\"2.5\" width=\"4\" height=\"3\"/></g></svg>") },
	{ _T("inner::images/icon/pause.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"6\" y1=\"4\" x2=\"6\" y2=\"12\"/><line x1=\"10\" y1=\"4\" x2=\"10\" y2=\"12\"/></g></svg>") },
	{ _T("inner::images/icon/pin.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><line x1=\"8\" y1=\"2\" x2=\"8\" y2=\"6\"/><path d=\"M5.5,6 H10.5 L9.5,9 V12 H6.5 V9 Z\"/></g></svg>") },
	{ _T("inner::images/icon/play.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M5,3 L12,8 L5,13 Z\"/></g></svg>") },
	{ _T("inner::images/icon/prev.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M11,4 L6,8 L11,12 Z\"/><rect x=\"3.5\" y=\"4\" width=\"1.5\" height=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/prev_track.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M11,4 L6,8 L11,12 Z\"/><rect x=\"3.5\" y=\"4\" width=\"1.5\" height=\"8\"/></g></svg>") },
	{ _T("inner::images/icon/print.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"4.5,6 4.5,3 11.5,3 11.5,6\"/><rect x=\"2.5\" y=\"6\" width=\"11\" height=\"5\"/><rect x=\"4.5\" y=\"9.5\" width=\"7\" height=\"4\"/></g></svg>") },
	{ _T("inner::images/icon/redo.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M12,7 A5,5 0 1 0 12,11\"/><polyline points=\"12,3.5 12,7 8.5,7\"/></g></svg>") },
	{ _T("inner::images/icon/refresh.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M12.5,8 A4.5,4.5 0 1 1 11,4.7\"/><polyline points=\"11,1.8 11,4.7 8.1,4.7\"/></g></svg>") },
	{ _T("inner::images/icon/reset.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,8 A4,4 0 1 0 8,4\"/><polyline points=\"4,4.5 4,8 7.5,8\"/></g></svg>") },
	{ _T("inner::images/icon/restore.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><rect x=\"5\" y=\"3\" width=\"8\" height=\"8\"/><polyline points=\"3,5 3,13 11,13\"/></g></svg>") },
	{ _T("inner::images/icon/save.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,3 H10.5 L13,5.5 V13 H3 Z\"/><polyline points=\"5.5,3 5.5,6 10,6 10,3\"/><rect x=\"5.5\" y=\"9\" width=\"5\" height=\"4\"/></g></svg>") },
	{ _T("inner::images/icon/saveas.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,3 H10 L12.5,5.5 V12 H3 Z\"/><polyline points=\"5.5,3 5.5,6 9.5,6 9.5,3\"/><line x1=\"11.5\" y1=\"10\" x2=\"11.5\" y2=\"14\"/><line x1=\"9.5\" y1=\"12\" x2=\"13.5\" y2=\"12\"/></g></svg>") },
	{ _T("inner::images/icon/search.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"7\" cy=\"7\" r=\"4\"/><line x1=\"10\" y1=\"10\" x2=\"13.5\" y2=\"13.5\"/></g></svg>") },
	{ _T("inner::images/icon/settings.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"8\" cy=\"8\" r=\"2.5\"/><path d=\"M8,1.5 V3.8 M8,12.2 V14.5 M1.5,8 H3.8 M12.2,8 H14.5 M3.4,3.4 L5,5 M11,11 L12.6,12.6 M12.6,3.4 L11,5 M5,11 L3.4,12.6\"/></g></svg>") },
	{ _T("inner::images/icon/share.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"4\" cy=\"8\" r=\"1.6\"/><circle cx=\"12\" cy=\"4\" r=\"1.6\"/><circle cx=\"12\" cy=\"12\" r=\"1.6\"/><line x1=\"5.4\" y1=\"7.2\" x2=\"10.6\" y2=\"4.8\"/><line x1=\"5.4\" y1=\"8.8\" x2=\"10.6\" y2=\"11.2\"/></g></svg>") },
	{ _T("inner::images/icon/star.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polygon points=\"8,2.5 9.6,6 13.5,6.4 10.6,9 11.4,12.9 8,10.9 4.6,12.9 5.4,9 2.5,6.4 6.4,6\"/></g></svg>") },
	{ _T("inner::images/icon/stop.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><rect x=\"4.5\" y=\"4.5\" width=\"7\" height=\"7\"/></g></svg>") },
	{ _T("inner::images/icon/undo.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M4,7 A5,5 0 1 1 4,11\"/><polyline points=\"4,3.5 4,7 7.5,7\"/></g></svg>") },
	{ _T("inner::images/icon/up.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><polyline points=\"3,10 8,5 13,10\"/></g></svg>") },
	{ _T("inner::images/icon/up_solid.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"#000000\" stroke=\"none\"><path d=\"M8,3 L13,9.5 L3,9.5 Z\"/></g></svg>") },
	{ _T("inner::images/icon/upload.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M8,9 V2\"/><polyline points=\"5,5 8,2 11,5\"/><path d=\"M3,11 V13 H13 V11\"/></g></svg>") },
	{ _T("inner::images/icon/user.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><circle cx=\"8\" cy=\"5\" r=\"2.5\"/><path d=\"M3.5,13.5 A4.5,4.5 0 0 1 12.5,13.5\"/></g></svg>") },
	{ _T("inner::images/icon/volume.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><g fill=\"none\" stroke=\"#000000\" stroke-width=\"1.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M3,6 H6 L9,3 V13 L6,10 H3 Z\"/><path d=\"M11,6 a3,3 0 0 1 0,4\"/></g></svg>") },
	{ _T("inner::images/scrollbar/hscrollbar_button1.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\"> <path fill=\"#000000\" d=\"M10,3 L5,8 L10,13 Z\"/> </svg>") },
	{ _T("inner::images/scrollbar/hscrollbar_button2.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\"> <path fill=\"#000000\" d=\"M6,3 L11,8 L6,13 Z\"/> </svg>") },
	{ _T("inner::images/scrollbar/hscrollbar_thumb.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 横向滚动条滑块形状：常态 / 悬停 / 按下共用，颜色由 fillcolor 覆盖 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"60\" height=\"12\" viewBox=\"0 0 60 12\">   <rect x=\"0\" y=\"1\" width=\"60\" height=\"10\" rx=\"5\" ry=\"5\" fill=\"#000000\"/> </svg>") },
	{ _T("inner::images/scrollbar/hscrollbar_track.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 横向滚动条 rail：2 条竖线，无边框，fillcolor 仅覆盖线条 --> <!-- 侧边上下边距各 3px（rail 高 12 的 1/4），竖线高 6px、厚 4px --> <!-- 两条线紧邻：x=6 + x=14，间隔 4px（viewBox 内），居中对称 --> <!-- PaintRail 高固定 12，viewBox 高 12 → 竖向不缩放 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"24\" height=\"12\" viewBox=\"0 0 24 12\">   <rect x=\"6\"  y=\"3\" width=\"4\" height=\"6\" fill=\"#000000\"/>   <rect x=\"14\" y=\"3\" width=\"4\" height=\"6\" fill=\"#000000\"/> </svg>") },
	{ _T("inner::images/scrollbar/vscrollbar_button1.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\"> <path fill=\"#000000\" d=\"M3,10 L8,5 L13,10 Z\"/> </svg>") },
	{ _T("inner::images/scrollbar/vscrollbar_button2.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\"> <path fill=\"#000000\" d=\"M3,6 L8,11 L13,6 Z\"/> </svg>") },
	{ _T("inner::images/scrollbar/vscrollbar_thumb.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 竖向滚动条滑块形状：常态 / 悬停 / 按下共用，颜色由 fillcolor 覆盖 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12\" height=\"60\" viewBox=\"0 0 12 60\">   <rect x=\"1\" y=\"0\" width=\"10\" height=\"60\" rx=\"5\" ry=\"5\" fill=\"#000000\"/> </svg>") },
	{ _T("inner::images/scrollbar/vscrollbar_track.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 竖向滚动条 rail：2 条横线，无边框，fillcolor 仅覆盖线条 --> <!-- 侧边左右边距各 3px（rail 宽 12 的 1/4），横线宽 6px、厚 4px --> <!-- 两条线紧邻：y=6 + y=14，间隔 4px（viewBox 内），居中对称 --> <!-- PaintRail 缩到 12 高，viewBox 高 24 → 缩放比 0.5，缩后线条厚 2px、间隔 2px --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12\" height=\"24\" viewBox=\"0 0 12 24\">   <rect x=\"3\" y=\"6\"  width=\"6\" height=\"4\" fill=\"#000000\"/>   <rect x=\"3\" y=\"14\" width=\"6\" height=\"4\" fill=\"#000000\"/> </svg>") },
	{ _T("inner::images/slider/thumb.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16px\" height=\"16px\" viewBox=\"0 0 16 16\"><circle cx=\"8\" cy=\"8\" r=\"6\" fill=\"#000000\" stroke=\"#000000\" stroke-width=\"2\"/></svg>") },
	{ _T("inner::images/spin/spin_down.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12px\" height=\"12px\" viewBox=\"0 0 12 12\"><path fill=\"#000000\" d=\"M2.5,3.5 L9.5,3.5 L6,8 Z\"/></svg>") },
	{ _T("inner::images/spin/spin_up.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12px\" height=\"12px\" viewBox=\"0 0 12 12\"><path fill=\"#000000\" d=\"M6,4 L9.5,8.5 L2.5,8.5 Z\"/></svg>") },
	{ _T("inner::images/tabctrl/tab.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"100\" height=\"40\" viewBox=\"0 0 100 40\"><path d=\"M10,1 H90 Q99,1 99,10 V39 H1 V10 Q1,1 10,1 Z\" fill=\"#000000\" stroke=\"#000000\" stroke-width=\"2\" stroke-linejoin=\"round\"/></svg>") },
	{ _T("inner::images/tree/folder_closed.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12px\" height=\"12px\" viewBox=\"0 0 12 12\"><path fill=\"#000000\" d=\"M4.5,3.5 L8.5,6 L4.5,8.5 Z\"/></svg>") },
	{ _T("inner::images/tree/folder_open.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?><svg xmlns=\"http://www.w3.org/2000/svg\" width=\"12px\" height=\"12px\" viewBox=\"0 0 12 12\"><path fill=\"#000000\" d=\"M3.5,4.5 L8.5,4.5 L6,8.5 Z\"/></svg>") },
	{ _T("inner::images/window/about.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1676870295062\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"2772\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"200\" height=\"200\"><path d=\"M512 938.666667c235.648 0 426.666667-191.018667 426.666667-426.666667S747.648 85.333333 512 85.333333 85.333333 276.352 85.333333 512s191.018667 426.666667 426.666667 426.666667z m0 85.333333C229.248 1024 0 794.752 0 512S229.248 0 512 0s512 229.248 512 512-229.248 512-512 512z\" fill=\"#3D3D3D\" p-id=\"2773\"></path><path d=\"M520.96 232.106667c-62.293333 0-111.786667 17.92-147.626667 54.613333-36.693333 35.84-54.613333 84.48-54.613333 146.773333h90.453333c0-37.546667 7.68-67.413333 23.04-87.893333 17.066667-23.893333 45.226667-35.84 83.626667-35.84 30.72 0 54.613333 8.533333 71.68 25.6 16.213333 17.066667 24.746667 40.106667 24.746667 69.973333 0 22.186667-7.68 42.666667-23.04 62.293334l-14.506667 16.213333c-52.906667 46.933333-85.333333 81.92-97.28 105.813333-11.093333 22.186667-16.213333 49.493333-16.213333 81.066667v14.506667h91.306666v-14.506667c0-21.333333 4.266667-40.106667 13.653334-57.173333 7.68-15.36 19.626667-29.866667 34.986666-43.52 40.96-34.986667 64.853333-57.173333 72.533334-66.56 20.48-27.306667 31.573333-62.293333 31.573333-104.106667 0-51.2-17.066667-92.16-50.346667-122.026667-34.133333-30.72-78.506667-45.226667-133.973333-45.226666z m-14.506667 499.2c-17.92 0-32.426667 5.12-43.52 17.066666-12.8 11.093333-18.773333 25.6-18.773333 43.52 0 17.066667 5.973333 31.573333 18.773333 43.52 11.093333 11.946667 25.6 17.92 43.52 17.92 17.066667 0 32.426667-5.973333 45.226667-17.066666 11.946667-11.946667 17.92-26.453333 17.92-44.373334 0-17.92-5.973333-32.426667-17.92-43.52-11.946667-11.946667-27.306667-17.066667-45.226667-17.066666z\" fill=\"#3D3D3D\" p-id=\"2774\"></path></svg>") },
	{ _T("inner::images/window/close.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1617546263191\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"6089\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"16\" height=\"16\"><defs><style type=\"text/css\"></style></defs><path d=\"M818.901333 215.509333a32 32 0 0 1 0 45.226667l-256.426666 256.448 256.426666 256.448a32 32 0 1 1-45.269333 45.269333l-256.426667-256.469333-256.448 256.469333a32 32 0 0 1-45.248-45.269333l256.448-256.448-256.448-256.426667a32 32 0 0 1 45.226667-45.248l256.469333 256.426667 256.426667-256.426667a32 32 0 0 1 45.269333 0z\" p-id=\"6090\"></path></svg>") },
	{ _T("inner::images/window/maximize.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1617544834101\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"5534\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"16\" height=\"16\"><defs><style type=\"text/css\"></style></defs><path d=\"M204.8 256a51.2 51.2 0 0 0-51.2 51.2v409.6a51.2 51.2 0 0 0 51.2 51.2h614.4a51.2 51.2 0 0 0 51.2-51.2V307.2a51.2 51.2 0 0 0-51.2-51.2H204.8z m0-51.2h614.4a102.4 102.4 0 0 1 102.4 102.4v409.6a102.4 102.4 0 0 1-102.4 102.4H204.8a102.4 102.4 0 0 1-102.4-102.4V307.2a102.4 102.4 0 0 1 102.4-102.4z\" p-id=\"5535\"></path></svg>") },
	{ _T("inner::images/window/menu.svg"), _T("<?xml version=\"1.0\" encoding=\"UTF-8\"?> <!-- 菜单：16x16 三条横线，颜色由 fillcolor 覆盖 --> <svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\">   <rect x=\"3\" y=\"4\" width=\"10\" height=\"1.6\" fill=\"#000000\"/>   <rect x=\"3\" y=\"7.2\" width=\"10\" height=\"1.6\" fill=\"#000000\"/>   <rect x=\"3\" y=\"10.4\" width=\"10\" height=\"1.6\" fill=\"#000000\"/> </svg>") },
	{ _T("inner::images/window/menu2.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1617545080382\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"24113\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"16\" height=\"16\"><defs><style type=\"text/css\"></style></defs><path d=\"M845.603967 489.488926l-315.493554 289.428099-315.493553-289.428099a39.842909 39.842909 0 0 0-53.146447 0 34.426711 34.426711 0 0 0-11.170909 25.049917 33.140364 33.140364 0 0 0 11.170909 24.711405l341.897521 313.800992a39.775207 39.775207 0 0 0 26.742479 10.155372 40.41838 40.41838 0 0 0 26.74248-10.155372l341.89752-313.800992a34.426711 34.426711 0 0 0 11.170909-25.049917 33.140364 33.140364 0 0 0-11.170909-24.711405 39.842909 39.842909 0 0 0-53.146446 0z\" p-id=\"24114\"></path><path d=\"M503.706446 577.163636a40.282975 40.282975 0 0 0 53.484959 0l341.897521-313.800991a34.426711 34.426711 0 0 0 11.170909-25.049918 33.140364 33.140364 0 0 0-11.170909-24.711405 39.842909 39.842909 0 0 0-53.146447 0l-315.493553 289.428099-315.493554-289.428099a39.842909 39.842909 0 0 0-53.146446 0 34.426711 34.426711 0 0 0-11.170909 25.049918 33.140364 33.140364 0 0 0 11.170909 24.711405z\" p-id=\"24115\"></path></svg>") },
	{ _T("inner::images/window/minimize.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1617546530840\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"4841\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"16\" height=\"16\"><defs><style type=\"text/css\"></style></defs><path d=\"M98.23 451.003l829.685-1.992 0.154 64-829.685 1.992z\" fill=\"\" p-id=\"4842\"></path></svg>") },
	{ _T("inner::images/window/restore.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1617544723619\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"1125\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"16\" height=\"16\"><defs><style type=\"text/css\"></style></defs><path d=\"M512 1255.489906\" p-id=\"1126\"></path><path d=\"M865.682191 310.085948l-554.675195 0c-14.634419 0-26.403358 11.973616-26.403358 26.710374L284.603638 423.681791l-92.309414 0c-14.634419 0-26.403358 11.973616-26.403358 26.710374l0 349.998001c0 14.634419 11.768939 26.505697 26.403358 26.505697l554.675195 0c14.634419 0 26.710374-11.871277 26.710374-26.505697L773.679792 713.30002l92.002399 0c14.634419 0 26.710374-11.871277 26.710374-26.505697l0-349.998001C892.392564 322.059564 880.31661 310.085948 865.682191 310.085948zM728.65081 781.86688 210.817509 781.86688 210.817509 468.710774l517.8333 0L728.65081 781.86688zM847.363582 668.271037l-73.68379 0L773.679792 450.392165c0-14.634419-12.075954-26.710374-26.710374-26.710374L329.530282 423.681791l0-68.56686 517.8333 0L847.363582 668.271037z\" p-id=\"1127\"></path></svg>") },
	{ _T("inner::images/window/skin.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1734400000001\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"skin\"><path d=\"M256 192 L416 192 C464 256 560 256 608 192 L768 192 L928 384 L768 448 L704 384 L704 864 L320 864 L320 384 L256 448 L96 384 Z\" fill=\"#3D3D3D\" p-id=\"skin-path\"/></svg>") },
	{ _T("inner::images/window/theme.svg"), _T("<?xml version=\"1.0\" standalone=\"no\"?><!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\"><svg t=\"1797500197377\" class=\"icon\" viewBox=\"0 0 1024 1024\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\" p-id=\"3377\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"200\" height=\"200\"><path d=\"M512 96C229.696 96 0 325.696 0 608c0 90.368 30.304 174.496 85.344 236.896 55.264 62.624 129.152 97.12 208.128 97.12 81.568 0 161.536-36.832 231.264-106.592l2.272-2.496c65.792-81.472 132.896-121.056 205.088-121.056 46.72 0 89.216 15.872 126.688 29.92 30.336 11.328 56.576 21.12 81.216 21.12C1024 762.912 1024 654.336 1024 608c0-282.304-229.696-512-512-512z m428 602.912c-13.088 0-35.296-8.288-58.784-17.088-40.48-15.136-90.848-33.952-149.12-33.952-92.352 0-175.328 46.944-253.76 143.456-57.184 56.704-121.056 86.688-184.832 86.688-60.352 0-117.216-26.784-160.128-75.456C88.64 751.872 64 682.784 64 608 64 360.96 264.96 160 512 160s448 200.96 448 448c0 27.328-1.952 90.912-20 90.912z m-203.296-182.848a64 64 0 1 0 128 0 64 64 0 1 0-128 0z m-343.68-202.688a64 64 0 1 0 128 0 64 64 0 1 0-128 0z m215.68 26.688a64 64 0 1 0 128 0 64 64 0 1 0-128 0z m-381.312 112a64 64 0 1 0 128 0 64 64 0 1 0-128 0zM182.4 698.752a96 96 0 1 0 192 0 96 96 0 1 0-192 0z\" p-id=\"3378\"></path></svg>") },
};

const TThemeFile* CThemeBase::FindThemeFile(LPCTSTR sName) const
{
	if (sName == NULL)
		return NULL;
	// 以 "inner::" 开头的路径都表示内部资源
	static const TCHAR kInnerPrefix[] = _T("inner::");
	const int nPrefixLen = (int)(sizeof(kInnerPrefix) / sizeof(kInnerPrefix[0])) - 1;
	if (_tcsnicmp(sName, kInnerPrefix, nPrefixLen) != 0)
		return NULL;
	return m_mapSvg.Find(sName);
}


CThemeBase::CThemeBase()
	: m_bImageMapBuilt(false), m_bColorMapBuilt(false)
{
	m_mapSvg.SetAutoDeleteItem();
	const int nCount = (int)(sizeof(kBuiltinSvgSources) / sizeof(kBuiltinSvgSources[0]));
	for (int i = 0; i < nCount; ++i)
	{
		TThemeFile* pSvg = new TThemeFile;
		pSvg->sName = kBuiltinSvgSources[i].pszName;
		pSvg->sContent = kBuiltinSvgSources[i].pszContent;
		m_mapSvg.Set(pSvg->sName.GetData(), pSvg);
	}
	m_mapIcon.SetAutoDeleteItem();
	m_mapColor.SetAutoDeleteItem();
}

CThemeBase::~CThemeBase()
{
}

uiBool CThemeBase::Load(LPCTSTR sName, CUIFile &f)
{
	if (!m_xml.load_buffer(f.GetData(), f.GetSize()))
		return false;

	m_sName = sName;
	m_bImageMapBuilt = false;
	m_mapIcon.RemoveAll();
	m_bColorMapBuilt = false;
	m_mapColor.RemoveAll();
	return true;
}

void CThemeBase::BuildImageMap()
{
	m_mapIcon.RemoveAll();
	m_bImageMapBuilt = true;

	CXmlNodeUI root = m_xml.child(_T("theme"));
	if (!root) return;

	for (CXmlNodeUI node = root.child(_T("Icon")); node; node = node.next_sibling(_T("Icon")))
	{
		CDuiString sName = node.attribute(_T("name")).as_string();
		CDuiString sImage = node.attribute(_T("image")).as_string();
		if (sName.IsEmpty() || sImage.IsEmpty())
			continue;

		TThemeIcon* pImage = new TThemeIcon;
		pImage->sName = sName;
		pImage->sImage = sImage;
		m_mapIcon.Set(pImage->sName.GetData(), pImage);
	}
}

const TThemeIcon* CThemeBase::FindThemeIcon(LPCTSTR sName)
{
	if (sName == NULL || *sName == _T('\0'))
		return NULL;
	if (!m_bImageMapBuilt)
		BuildImageMap();
	return m_mapIcon.Find(sName);
}

void CThemeBase::BuildColorMap()
{
	m_mapColor.RemoveAll();
	m_bColorMapBuilt = true;

	CXmlNodeUI root = m_xml.child(_T("theme"));
	if (!root) return;

	for (CXmlNodeUI node = root.child(_T("Color")); node; node = node.next_sibling(_T("Color")))
	{
		CDuiString sName = node.attribute(_T("name")).as_string();
		if (sName.IsEmpty())
			continue;

		CXmlAttributeUI valueAttr = node.attribute(_T("clr"));
		if (!valueAttr)
			valueAttr = node.attribute(_T("value"));
		if (!valueAttr)
			valueAttr = node.attribute(_T("color"));
		if (!valueAttr)
			continue;

		CDuiString sValue = valueAttr.as_string();
		if (sValue.IsEmpty())
			continue;

		CDuiColor color;
		if (!color.FromString(sValue.GetData()))
			continue;

		TThemeColor* pColor = new TThemeColor;
		pColor->sName = sName;
		pColor->color = color;
		m_mapColor.Set(pColor->sName.GetData(), pColor);
	}
}

const TThemeColor* CThemeBase::FindThemeColor(LPCTSTR sName)
{
	if (sName == NULL || *sName == _T('\0'))
		return NULL;
	if (!m_bColorMapBuilt)
		BuildColorMap();
	return m_mapColor.Find(sName);
}

bool CThemeBase::ResolveThemeColor(LPCTSTR sName, CDuiColor& color)
{
	const TThemeColor* pColor = FindThemeColor(sName);
	if (pColor == NULL)
		return false;
	color = pColor->color;
	return true;
}

bool CThemeBase::GetLocalThemeList(CDuiStringArray &arr)
{
	CXmlNodeUI root = m_xml.child(_T("theme"));
	if (!root) return false;

	for (CXmlNodeUI node = root.first_child(); node; node = node.next_sibling())
	{
		if(_tcsicmp(node.name(), _T("Color")) == 0) continue;
		if(_tcsicmp(node.name(), _T("Font")) == 0) continue;
		if(_tcsicmp(node.name(), _T("Window")) == 0) continue;

		arr.Add(node.name());
	}
	return true;
}

void CThemeBase::SetName(LPCTSTR sName)
{
	m_sName = sName;
}

CDuiString CThemeBase::GetName() const
{
	return m_sName;
}

CXmlNodeUI CThemeBase::GetNode(LPCTSTR sName)
{
	return m_xml.child_auto(_T("theme")).child_auto(sName);
}

CXmlNodeUI CThemeBase::AddNode(LPCTSTR sNodeName)
{
	return m_xml.child_auto(_T("theme")).append_child(sNodeName);
}

void CThemeBase::SetAttr(CXmlNodeUI node, LPCTSTR sName, LPCTSTR sValue)
{
	node.attribute_auto(sName).set_value(sValue);
}

void CThemeBase::ApplyFont(CPaintManagerUI* pManager)
{
	if (pManager == NULL) return;
	CXmlNodeUI root = m_xml.child(_T("theme"));
	if (!root) return;

	for (CXmlNodeUI node = root.child(_T("Font")); node; node = node.next_sibling(_T("Font")))
	{
		CDuiString id = node.attribute(_T("id")).as_string();
		CDuiString pFontName = node.attribute(_T("name")).as_string();
		int size = node.attribute(_T("size")).as_int(12);
		bool bold = node.attribute(_T("bold")).as_bool();
		bool underline = node.attribute(_T("underline")).as_bool();
		bool italic = node.attribute(_T("italic")).as_bool();
		bool defaultfont = node.attribute(_T("default")).as_bool();
		bool shared = node.attribute(_T("shared")).as_bool();

		if (!id.IsEmpty() && id != _T("-1"))
		{
			TFontInfo info;
			info.id = id;
			info.sFontName = pFontName;
			info.iSize = size;
			info.bBold = bold;
			info.bUnderline = underline;
			info.bItalic = italic;
			pManager->AddFontInfo(info, defaultfont, shared);
		}
	}
}

void CThemeBase::ApplyWindow(CPaintManagerUI* pManager)
{
	if (pManager == NULL) return;
	CXmlNodeUI node = m_xml.child(_T("theme")).child(_T("Window"));

	CDialogBuilder builder;
	for (CXmlAttributeUI attr = node.first_attribute(); attr; attr = attr.next_attribute())
	{
		builder.ApplyWindowAttribute(attr, pManager);
	}
}

void CThemeBase::ApplyControls(CControlUI* pControl)
{
	if (pControl == NULL) return;

	CDuiString sThemeName = pControl->GetTheme();

	// theme="none" 明确不使用主题风格
	if (sThemeName.CompareNoCase(_T("none")) == 0)
		return;

	// 默认按控件类型去匹配
	if (sThemeName.CompareNoCase(_T("default")) == 0 || sThemeName.IsEmpty())
		sThemeName = pControl->GetClass();

	// 递归查找：先继承 parent，再应用自身（支持多层继承链）
	applyNodeRecursive(pControl, sThemeName, 0);
}

void CThemeBase::applyNodeRecursive(CControlUI* pControl, const CDuiString& sNodeName, int nDepth)
{
	if (nDepth > 10) return; // 防止循环继承

	CXmlNodeUI node = m_xml.child(_T("theme")).child(sNodeName);
	if (!node) return;

	// 1. 先递归应用 parent 的属性
	CDuiString sParent = node.attribute(_T("parent")).as_string();
	if (!sParent.IsEmpty())
	{
		applyNodeRecursive(pControl, sParent, nDepth + 1);
	}

	// 2. 再应用当前节点自身的属性（会覆盖 parent 同名属性）
	for (CXmlAttributeUI attr = node.first_attribute(); attr; attr = attr.next_attribute())
	{
		const CDuiString& sName = attr.name();
		if (_tcsicmp(sName, _T("class")) == 0) continue;
		if (_tcsicmp(sName, _T("parent")) == 0) continue;
		pControl->SetAttribute(sName, attr.value());
	}
}

} // namespace DuiLib
