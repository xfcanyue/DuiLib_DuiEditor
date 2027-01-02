#include "StdAfx.h"

namespace DuiLib {


CThemeBlue::CThemeBlue()
{
	CDuiXmlNode node;

	SetName(_T("blue"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::normalimage"));
	SetAttr(node, _T("clr"), _T("0xFF595959"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::hotimage"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::pushedimage"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::focusedimage"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::disabledimage"));
	SetAttr(node, _T("clr"), _T("0xFFCCCCCC"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedimage"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedhotimage"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedpushedimage"));
	SetAttr(node, _T("clr"), _T("0xFF004578"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selecteddisabledimage"));
	SetAttr(node, _T("clr"), _T("0xFFCCCCCC"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::normaltext"));
	SetAttr(node, _T("clr"), _T("0xFF000000"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::hottext"));
	SetAttr(node, _T("clr"), _T("0xFF000000"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::pushedtext"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::focusedtext"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::disabledtext"));
	SetAttr(node, _T("clr"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedtext"));
	SetAttr(node, _T("clr"), _T("0xFF000000"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedhottext"));
	SetAttr(node, _T("clr"), _T("0xFF000000"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedpushedtext"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selecteddisabledtext"));
	SetAttr(node, _T("clr"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::normalborder"));
	SetAttr(node, _T("clr"), _T("0xFFCCCCCC"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::hotborder"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::pushedborder"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::focusedborder"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::disabledborder"));
	SetAttr(node, _T("clr"), _T("0xFFE6E6E6"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedborder"));
	SetAttr(node, _T("clr"), _T("0xFF0078D7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedhotborder"));
	SetAttr(node, _T("clr"), _T("0xFF005A9E"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedpushedborder"));
	SetAttr(node, _T("clr"), _T("0xFF004578"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selecteddisabledborder"));
	SetAttr(node, _T("clr"), _T("0xFFE6E6E6"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::normalbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFFFFFFF"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::hotbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFE5F3FF"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::pushedbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFCCE4F7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::focusedbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFFFFFFF"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::disabledbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFF2F2F2"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFCCE4F7"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedhotbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFE5F3FF"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selectedpushedbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFF99C9E9"));

	node = AddNode(_T("Color"));
	SetAttr(node, _T("name"), _T("color::selecteddisabledbkcolor"));
	SetAttr(node, _T("clr"), _T("0xFFF2F2F2"));

	// 语义字体（font::*）
	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::title"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("24"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::subtitle"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("16"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::body"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("12"));
	SetAttr(node, _T("default"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::caption"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("11"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::small"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("10"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::code"));
	SetAttr(node, _T("name"), _T("Consolas"));
	SetAttr(node, _T("size"), _T("12"));
	SetAttr(node, _T("shared"), _T("true"));

	// HTML 风格标题（font::h1 ~ font::h6）
	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h1"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("32"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h2"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("24"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h3"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("20"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h4"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("16"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h5"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("14"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Font"));
	SetAttr(node, _T("id"), _T("font::h6"));
	SetAttr(node, _T("name"), _T("微软雅黑"));
	SetAttr(node, _T("size"), _T("12"));
	SetAttr(node, _T("bold"), _T("true"));
	SetAttr(node, _T("shared"), _T("true"));

	node = AddNode(_T("Window"));
	SetAttr(node, _T("defaultfontcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledfontcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("linkfontcolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("linkhoverfontcolor"), _T("0xFF005A9E"));
	SetAttr(node, _T("selectedcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("shadowcolor"), _T("0xFF808080"));
	SetAttr(node, _T("sizebox"), _T("0,0,4,4"));
	SetAttr(node, _T("caption"), _T("0,0,0,20"));

	node = AddNode(_T("Window.caption"));
	SetAttr(node, _T("height"), _T("20"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("gradient"), _T("ver"));
	SetAttr(node, _T("bkcolor"), _T("0xFFA2A4D7"));
	SetAttr(node, _T("bkcolor2"), _T("0xFFA2A4D7"));
	SetAttr(node, _T("bkcolor3"), _T("0xFFA2A4D7"));

	node = AddNode(_T("Window.body"));
	SetAttr(node, _T("gradient"), _T("ver"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("bkcolor2"), _T("0xFFF8F8F8"));

	node = AddNode(_T("VScrollBar"));
	SetAttr(node, _T("width"), _T("12"));
	SetAttr(node, _T("showbutton1"), _T("false"));
	SetAttr(node, _T("showbutton2"), _T("false"));
	SetAttr(node, _T("railnormalimage"), _T("file='inner::images/scrollbar/vscrollbar_track.svg' width='12' height='24' fillcolor='#FFF2F2F2'"));
	SetAttr(node, _T("thumbnormalimage"), _T("file='inner::images/scrollbar/vscrollbar_thumb.svg' width='12' height='60' fillcolor='#FFCDCDCD' corner='5,5,5,5'"));
	SetAttr(node, _T("thumbhotimage"), _T("file='inner::images/scrollbar/vscrollbar_thumb.svg' width='12' height='60' fillcolor='#FFA6A6A6' corner='5,5,5,5'"));
	SetAttr(node, _T("thumbpushedimage"), _T("file='inner::images/scrollbar/vscrollbar_thumb.svg' width='12' height='60' fillcolor='#FF7A7A7A' corner='5,5,5,5'"));

	node = AddNode(_T("HScrollBar"));
	SetAttr(node, _T("height"), _T("12"));
	SetAttr(node, _T("hor"), _T("true"));
	SetAttr(node, _T("showbutton1"), _T("false"));
	SetAttr(node, _T("showbutton2"), _T("false"));
	SetAttr(node, _T("railnormalimage"), _T("file='inner::images/scrollbar/hscrollbar_track.svg' width='24' height='12' fillcolor='#FFF2F2F2'"));
	SetAttr(node, _T("thumbnormalimage"), _T("file='inner::images/scrollbar/hscrollbar_thumb.svg' width='60' height='12' fillcolor='#FFCDCDCD' corner='5,5,5,5'"));
	SetAttr(node, _T("thumbhotimage"), _T("file='inner::images/scrollbar/hscrollbar_thumb.svg' width='60' height='12' fillcolor='#FFA6A6A6' corner='5,5,5,5'"));
	SetAttr(node, _T("thumbpushedimage"), _T("file='inner::images/scrollbar/hscrollbar_thumb.svg' width='60' height='12' fillcolor='#FF7A7A7A' corner='5,5,5,5'"));

	node = AddNode(_T("Label"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("textpadding"), _T("0,0,2,0"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Text"));
	SetAttr(node, _T("textcolor"), _T("0xFF595959"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("RollText"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Button"));
	SetAttr(node, _T("textcolor"), _T("#FF000000"));
	SetAttr(node, _T("hottextcolor"), _T("#FF000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("0xFF005A9E"));
	SetAttr(node, _T("focusedtextcolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#F2F2F2' strokecolor='#CCCCCC' "));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#CCE4F7' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#99C9E9' strokecolor='#005A9E'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#F2F2F2' strokecolor='#E6E6E6'"));

	node = AddNode(_T("Button.shap.round2"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#F2F2F2' strokecolor='#CCCCCC'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#CCE4F7' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#99C9E9' strokecolor='#005A9E'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/rect.svg' round='2' fillcolor='#F2F2F2' strokecolor='#E6E6E6'"));
	SetAttr(node, _T("textcolor"), _T("#000000"));
	SetAttr(node, _T("hottextcolor"), _T("#000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("#005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("#A6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));

	node = AddNode(_T("Button.shap.round5"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/rect.svg' round='5' fillcolor='#F2F2F2' strokecolor='#CCCCCC'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/rect.svg' round='5' fillcolor='#CCE4F7' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/rect.svg' round='5' fillcolor='#99C9E9' strokecolor='#005A9E'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/rect.svg' round='5' fillcolor='#F2F2F2' strokecolor='#E6E6E6'"));
	SetAttr(node, _T("textcolor"), _T("#000000"));
	SetAttr(node, _T("hottextcolor"), _T("#000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("#005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("#A6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));

	node = AddNode(_T("Button.shap.round10"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/rect.svg' round='10' fillcolor='#F2F2F2' strokecolor='#CCCCCC'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/rect.svg' round='10' fillcolor='#CCE4F7' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/rect.svg' round='10' fillcolor='#99C9E9' strokecolor='#005A9E'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/rect.svg' round='10' fillcolor='#F2F2F2' strokecolor='#E6E6E6'"));
	SetAttr(node, _T("textcolor"), _T("#000000"));
	SetAttr(node, _T("hottextcolor"), _T("#000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("#005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("#A6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));

	node = AddNode(_T("Button.shap.round20"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/rect.svg' round='20' fillcolor='#F2F2F2' strokecolor='#CCCCCC'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/rect.svg' round='20' fillcolor='#CCE4F7' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/rect.svg' round='20' fillcolor='#99C9E9' strokecolor='#005A9E'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/rect.svg' round='20' fillcolor='#F2F2F2' strokecolor='#E6E6E6'"));
	SetAttr(node, _T("textcolor"), _T("#000000"));
	SetAttr(node, _T("hottextcolor"), _T("#000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("#005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("#A6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));

	node = AddNode(_T("Button.shap.circle"));
	SetAttr(node, _T("fade"), _T("true"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/button/circle.svg' fillcolor='#F2F2F2' "));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/button/circle.svg' fillcolor='#CCE4F7' "));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/button/circle.svg' fillcolor='#99C9E9' "));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/button/circle.svg' fillcolor='#F2F2F2' "));
	SetAttr(node, _T("textcolor"), _T("#000000"));
	SetAttr(node, _T("hottextcolor"), _T("#000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("#005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("#A6A6A6"));
	SetAttr(node, _T("textpadding"), _T("20,0,20,0"));
	SetAttr(node, _T("cursor"), _T("hand"));

	node = AddNode(_T("Button.window.min"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/minimize.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/minimize.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/minimize.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.max"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/maximize.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/maximize.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/maximize.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.restore"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/restore.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/restore.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/restore.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.close"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#FFE81123"));
	SetAttr(node, _T("pushedbkcolor"), _T("#FFC50F1F"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/close.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/close.svg' fillcolor='#FFFFFFFF' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/close.svg' fillcolor='#FFFFFFFF' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.menu"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/menu.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/menu.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/menu.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.menu2"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/menu2.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/menu2.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/menu2.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.theme"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/theme.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/theme.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/theme.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.skin"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/skin.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/skin.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/skin.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("Button.window.about"));
	SetAttr(node, _T("bkcolor"), _T("#00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("#1A000000"));
	SetAttr(node, _T("pushedbkcolor"), _T("#33000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/window/about.svg' fillcolor='#FF404040' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/window/about.svg' fillcolor='#FF333333' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/window/about.svg' fillcolor='#FF000000' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("IconButton"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("pushedbkcolor"), _T("0xFF99C9E9"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("0xFF005A9E"));

	node = AddNode(_T("CheckBox"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("align"), _T("center"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("textpadding"), _T("20,0,0,0"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/check_off.svg' width='16' height='16' fillcolor='#FF595959' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/check_off.svg' width='16' height='16' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/check_off.svg' width='16' height='16' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/check_on.svg' width='16' height='16' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/check_on.svg' width='16' height='16' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/check_on.svg' width='16' height='16' fillcolor='#FF004578' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/check_off.svg' width='16' height='16' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/check_on.svg' width='16' height='16' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter'"));

	node = AddNode(_T("CheckBox.radio"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("align"), _T("left"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("textpadding"), _T("20,0,0,0"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/radio_off.svg' fillcolor='#FF595959' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/radio_off.svg' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/radio_off.svg' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/radio_on.svg' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/radio_on.svg' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/radio_on.svg' fillcolor='#FF004578' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/radio_off.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/radio_on.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("CheckBox.square"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("align"), _T("left"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("textpadding"), _T("20,0,0,0"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/square_off.svg' fillcolor='#FF595959' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/square_off.svg' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/square_off.svg' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/square_on.svg' fillcolor='#FF0078D7' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/square_on.svg' fillcolor='#FF005A9E' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/square_on.svg' fillcolor='#FF004578' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/square_off.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/square_on.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("CheckBox.switch.square"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/switch_square_off.svg' fillcolor='#FF595959' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/switch_square_off.svg' fillcolor='#FF0078D7' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/switch_square_off.svg' fillcolor='#FF005A9E' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/switch_square_on.svg' fillcolor='#FF0078D7' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/switch_square_on.svg' fillcolor='#FF005A9E' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/switch_square_on.svg' fillcolor='#FF004578' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/switch_square_off.svg' fillcolor='#FFCCCCCC' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/switch_square_on.svg' fillcolor='#FFCCCCCC' strokecolor='#FFFFFFFF'"));

	node = AddNode(_T("CheckBox.switch.oval"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/switch_oval_off.svg' fillcolor='#FF595959' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/switch_oval_off.svg' fillcolor='#FF0078D7' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/switch_oval_off.svg' fillcolor='#FF005A9E' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/switch_oval_on.svg' fillcolor='#FF0078D7' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/switch_oval_on.svg' fillcolor='#FF005A9E' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/switch_oval_on.svg' fillcolor='#FF004578' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/switch_oval_off.svg' fillcolor='#FFCCCCCC' strokecolor='#FFFFFFFF'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/switch_oval_on.svg' fillcolor='#FFCCCCCC' strokecolor='#FFFFFFFF'"));

	node = AddNode(_T("TabCtrl"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/tabctrl/tab.svg' fillcolor='#F2F2F2' fillcolor2='#E1E1E1' fillgradient='ver' strokecolor='#CCCCCC'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/tabctrl/tab.svg' fillcolor='#E5F3FF' fillcolor2='#CCE4F7' fillgradient='ver' strokecolor='#0078D7'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/tabctrl/tab.svg' fillcolor='#CCE4F7' fillcolor2='#99C9E9' fillgradient='ver' strokecolor='#005A9E'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/tabctrl/tab.svg' fillcolor='#FFFFFF' fillcolor2='#F2F2F2' fillgradient='ver' strokecolor='#0078D7'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/tabctrl/tab.svg' fillcolor='#F2F2F2' fillcolor2='#E6E6E6' fillgradient='ver' strokecolor='#E6E6E6'"));
	SetAttr(node, _T("textcolor"), _T("0xFF595959"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("textpadding"), _T("10,0,10,0"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("align"), _T("center"));
	SetAttr(node, _T("valign"), _T("vcenter"));

	node = AddNode(_T("Edit"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("nativebkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("nativetextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("hotbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("focusbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));

	node = AddNode(_T("IPAddress"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("hotbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("focusbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));

	node = AddNode(_T("RichEdit"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("tipvaluecolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("hotbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("focusbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("inset"), _T("4,0,4,0"));

	node = AddNode(_T("Combo"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("disabledbkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("pushedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("pushedtextcolor"), _T("0xFF005A9E"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("hotbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("focusbordercolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("pushedbordercolor"), _T("0xFF005A9E"));
	SetAttr(node, _T("itembkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("itemselectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("itemhotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("itemdisabledbkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("itemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemselectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemdisabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("dropbuttonsize"), _T("12,12"));
	SetAttr(node, _T("dropbuttonnormalimage"), _T("file='inner::images/combo/arrow_triangle.svg' width='16' height='16' fillcolor='#FF595959'"));
	SetAttr(node, _T("dropbuttonhotimage"), _T("file='inner::images/combo/arrow_triangle.svg' width='16' height='16' fillcolor='#FF0078D7'"));
	SetAttr(node, _T("dropbuttonpushedimage"), _T("file='inner::images/combo/arrow_triangle.svg' width='16' height='16' fillcolor='#FF005A9E'"));
	SetAttr(node, _T("dropbuttonfocusedimage"), _T("file='inner::images/combo/arrow_triangle.svg' width='16' height='16' fillcolor='#FF005A9E'"));
	SetAttr(node, _T("dropbuttondisabledimage"), _T("file='inner::images/combo/arrow_triangle.svg' width='16' height='16' fillcolor='#FFCCCCCC'"));

	node = AddNode(_T("Combo.chevron"));
	SetAttr(node, _T("parent"), _T("Combo"));
	SetAttr(node, _T("dropbuttonnormalimage"), _T("file='inner::images/combo/arrow_chevron.svg' fillcolor='#FF595959'"));
	SetAttr(node, _T("dropbuttonhotimage"), _T("file='inner::images/combo/arrow_chevron.svg' fillcolor='#FF0078D7'"));
	SetAttr(node, _T("dropbuttonpushedimage"), _T("file='inner::images/combo/arrow_chevron.svg' fillcolor='#FF005A9E'"));
	SetAttr(node, _T("dropbuttonfocusedimage"), _T("file='inner::images/combo/arrow_chevron.svg' fillcolor='#FF005A9E'"));
	SetAttr(node, _T("dropbuttondisabledimage"), _T("file='inner::images/combo/arrow_chevron.svg' fillcolor='#FFCCCCCC'"));

	node = AddNode(_T("ComboEx"));
	SetAttr(node, _T("parent"), _T("Combo"));

	node = AddNode(_T("DateTime"));
	SetAttr(node, _T("parent"), _T("Edit"));
	SetAttr(node, _T("textpadding"), _T("6,0,6,0"));

	node = AddNode(_T("DateTimeEx"));
	SetAttr(node, _T("parent"), _T("DateTime"));

	node = AddNode(_T("Spin"));
	SetAttr(node, _T("width"), _T("16"));
	SetAttr(node, _T("btnup"), _T("cursor=\"hand\" bordersize=\"0\" leftbordersize=\"1\" topbordersize=\"1\" rightbordersize=\"1\" bordercolor=\"#FFCCCCCC\" hotbordercolor=\"#FF0078D7\" pushedbordercolor=\"#FF005A9E\" disablebordercolor=\"#FFE6E6E6\" normalimage=\"file='inner::images/spin/spin_up.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF595959'\" hotimage=\"file='inner::images/spin/spin_up.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF0078D7'\" pushedimage=\"file='inner::images/spin/spin_up.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF005A9E'\" disabledimage=\"file='inner::images/spin/spin_up.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FFCCCCCC'\""));
	SetAttr(node, _T("btndown"), _T("cursor=\"hand\" bordersize=\"0\" leftbordersize=\"1\" topbordersize=\"1\" rightbordersize=\"1\" bottombordersize=\"1\" bordercolor=\"#FFCCCCCC\" hotbordercolor=\"#FF0078D7\" pushedbordercolor=\"#FF005A9E\" disablebordercolor=\"#FFE6E6E6\" normalimage=\"file='inner::images/spin/spin_down.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF595959'\" hotimage=\"file='inner::images/spin/spin_down.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF0078D7'\" pushedimage=\"file='inner::images/spin/spin_down.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF005A9E'\" disabledimage=\"file='inner::images/spin/spin_down.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FFCCCCCC'\""));

	node = AddNode(_T("Progress"));
	SetAttr(node, _T("bkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("bkcolor2"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("gradient"), _T("ver"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("borderround"), _T("2,2"));
	SetAttr(node, _T("forecolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));

	node = AddNode(_T("Slider"));
	SetAttr(node, _T("bkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("bkcolor2"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("gradient"), _T("ver"));
	SetAttr(node, _T("borderround"), _T("2,2"));
	SetAttr(node, _T("forecolor"), _T("0xFF0078D7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("thumbsize"), _T("14,14"));
	SetAttr(node, _T("foreimage"), _T("file='inner::images/slider/thumb.svg' width='14' height='14' fillcolor='#FFFFFFFF' strokecolor='#FF0078D7'"));
	SetAttr(node, _T("hotforeimage"), _T("file='inner::images/slider/thumb.svg' width='14' height='14' fillcolor='#FFFFFFFF' strokecolor='#FF106EBE'"));
	SetAttr(node, _T("disabledforeimage"), _T("file='inner::images/slider/thumb.svg' width='14' height='14' fillcolor='#FFE6E6E6' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("List"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("itembkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("itemselectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("itemhotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("itemdisabledbkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("itemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemselectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemdisabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("ListHeader"));
	SetAttr(node, _T("bkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("bordersize"), _T("1"));

	node = AddNode(_T("ListHeaderItem"));
	SetAttr(node, _T("bkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("pushedbkcolor"), _T("0xFF99C9E9"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));

	node = AddNode(_T("ListLabelElement"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("ListTextElement"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("ListContainerElement"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));

	node = AddNode(_T("TreeView"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("itembkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("itemselectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("itemhotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("itemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selitemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selitemhottextcolor"), _T("0xFF000000"));

	node = AddNode(_T("TreeNode"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selitemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selitemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("folderattr"), _T("cursor=\"hand\" bkcolor=\"0x00000000\" normalimage=\"file='inner::images/tree/folder_closed.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF595959'\" hotimage=\"file='inner::images/tree/folder_closed.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF0078D7'\" selectedimage=\"file='inner::images/tree/folder_open.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF595959'\" selectedhotimage=\"file='inner::images/tree/folder_open.svg' width='12' height='12' dest='0,0,12,12' align='center' valign='vcenter' fillcolor='#FF0078D7'\""));
	SetAttr(node, _T("checkboxattr"), _T("cursor=\"hand\" normalimage=\"file='inner::images/checkbox/square_off.svg' width='16' height='16' dest='0,0,16,16' align='center' valign='vcenter' fillcolor='#FF595959'\" hotimage=\"file='inner::images/checkbox/square_off.svg' width='16' height='16' dest='0,0,16,16' align='center' valign='vcenter' fillcolor='#FF0078D7'\" selectedimage=\"file='inner::images/checkbox/square_on.svg' width='16' height='16' dest='0,0,16,16' align='center' valign='vcenter' fillcolor='#FF0078D7'\" selectedhotimage=\"file='inner::images/checkbox/square_on.svg' width='16' height='16' dest='0,0,16,16' align='center' valign='vcenter' fillcolor='#FF005A9E'\""));

	node = AddNode(_T("Tree"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("indentwidth"), _T("32"));
	SetAttr(node, _T("viewline"), _T("true"));
	SetAttr(node, _T("nodeheight"), _T("32"));
	SetAttr(node, _T("multiselect"), _T("false"));
	SetAttr(node, _T("childpadding"), _T("0"));

	node = AddNode(_T("TreeItemFolder"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("width"), _T("16"));
	SetAttr(node, _T("height"), _T("16"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/tree/folder_closed.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF595959'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/tree/folder_closed.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF0078D7'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/tree/folder_open.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF595959'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/tree/folder_open.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF0078D7'"));

	node = AddNode(_T("TreeItemCheckBox"));
	SetAttr(node, _T("cursor"), _T("hand"));
	SetAttr(node, _T("width"), _T("16"));
	SetAttr(node, _T("height"), _T("16"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/square_off.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF595959'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/square_off.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF0078D7'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/square_on.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF0078D7'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/square_on.svg' width='16' height='16' dest='0,0,16,16' valign='vcenter' fillcolor='#FF005A9E'"));

	node = AddNode(_T("TreeItemIcon"));
	SetAttr(node, _T("width"), _T("16"));
	SetAttr(node, _T("height"), _T("16"));

	node = AddNode(_T("TreeItemText"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("textpadding"), _T("4,0,4,0"));

	node = AddNode(_T("TreeItem"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Menu"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("iconbkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("itemtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemhottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemselectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("itemdisabledtextcolor"), _T("0xFFA6A6A6"));
	SetAttr(node, _T("itemhotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("itemselectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("itemdisabledbkcolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("expandicon"), _T("icon::forward.normal"));
	SetAttr(node, _T("checkicon"), _T("icon::ok.normal"));
	SetAttr(node, _T("inset"), _T("0,2,2,2"));
	SetAttr(node, _T("itemtextpadding"), _T("30,0,10,0"));

	node = AddNode(_T("MenuElement"));
	SetAttr(node, _T("linecolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("0"));

	node = AddNode(_T("GroupBox"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("disablebordercolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("bordersize"), _T("1"));
	SetAttr(node, _T("borderround"), _T("2,2"));
	SetAttr(node, _T("textcolor"), _T("0xFF000000"));
	SetAttr(node, _T("disabledtextcolor"), _T("0xFFA6A6A6"));

	node = AddNode(_T("Picture"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));

	node = AddNode(_T("Tracker"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("bordercolor"), _T("0xFF000000"));

	node = AddNode(_T("Grid"));
	SetAttr(node, _T("bkcolor"), _T("0xFFFFFFFF"));
	SetAttr(node, _T("bordercolor"), _T("0xFFCCCCCC"));
	SetAttr(node, _T("rowheight"), _T("30"));
	SetAttr(node, _T("linecolor"), _T("0xFFF2F2F2"));
	SetAttr(node, _T("ascendingimage"), _T("file='inner::images/grid/sort_up.svg' fillcolor='#FF000000' dest='0,0,12,12' width='12' height='12'"));
	SetAttr(node, _T("descendingimage"), _T("file='inner::images/grid/sort_down.svg' fillcolor='#FF000000' dest='0,0,12,12' width='12' height='12'"));
	SetAttr(node, _T("sortenableimage"), _T("file='inner::images/grid/sort_enable.svg' fillcolor='#FF000000' dest='0,0,12,12' width='12' height='12'"));

	node = AddNode(_T("GridHeader"));

	node = AddNode(_T("GridBody"));

	node = AddNode(_T("GridFixedRow"));

	node = AddNode(_T("GridFixedCell"));
	SetAttr(node, _T("noprefix"), _T("true"));
	SetAttr(node, _T("bkcolor"), _T("0xFFE6E6E6"));

	node = AddNode(_T("GridFixedCellCheckBox"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("align"), _T("center"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("textpadding"), _T("20,0,0,0"));
	SetAttr(node, _T("bkcolor"), _T("0xFFE6E6E6"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("pushedbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("selectedbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("disabledbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF595959' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF0078D7' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF005A9E' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF0078D7' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF005A9E' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF004578' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("GridRow"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));

	node = AddNode(_T("GridCell"));
	SetAttr(node, _T("selectedbkcolor"), _T("0xFFCCE4F7"));
	SetAttr(node, _T("selectedtextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("hottextcolor"), _T("0xFF000000"));
	SetAttr(node, _T("noprefix"), _T("true"));

	node = AddNode(_T("GridCellEdit"));
	SetAttr(node, _T("parent"), _T("Edit"));

	node = AddNode(_T("GridCellCheckBox"));
	SetAttr(node, _T("autocalcwidth"), _T("true"));
	SetAttr(node, _T("align"), _T("center"));
	SetAttr(node, _T("valign"), _T("vcenter"));
	SetAttr(node, _T("textpadding"), _T("20,0,0,0"));
	SetAttr(node, _T("bkcolor"), _T("0x00000000"));
	SetAttr(node, _T("hotbkcolor"), _T("0xFFE5F3FF"));
	SetAttr(node, _T("pushedbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("selectedbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("disabledbkcolor"), _T("0x00000000"));
	SetAttr(node, _T("normalimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF595959' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("hotimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF0078D7' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("pushedimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FF005A9E' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF0078D7' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedhotimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF005A9E' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selectedpushedimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FF004578' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("disabledimage"), _T("file='inner::images/checkbox/check_off.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));
	SetAttr(node, _T("selecteddisabledimage"), _T("file='inner::images/checkbox/check_on.svg' fillcolor='#FFCCCCCC' dest='0,0,16,16' align='center' valign='vcenter' width='16' height='16'"));

	node = AddNode(_T("GridCellCombo"));
	SetAttr(node, _T("parent"), _T("Combo"));

	node = AddNode(_T("GridCellDateTime"));
	SetAttr(node, _T("parent"), _T("DateTime"));

	node = AddNode(_T("GridCellPicture"));
	SetAttr(node, _T("inset"), _T("1,1,1,1"));

	node = AddNode(_T("GridCellContainer"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::add.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/add.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::back_solid.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/back_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::calendar.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/calendar.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cancel.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cancel.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clear.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clear.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::clock.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/clock.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::close.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/close.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::copy.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/copy.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::cut.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/cut.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::delete.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/delete.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::down_solid.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/down_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::download.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/download.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::duilib.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/duilib.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::edit.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/edit.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::export.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/export.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::file.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/file.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::first.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/first.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::forward_solid.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/forward_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::fullscreen.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/fullscreen.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::heart.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/heart.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::help.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/help.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::home.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/home.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::import.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/import.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::info.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/info.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::last.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/last.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::loop.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/loop.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::maximize.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/maximize.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::menu.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/menu.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::message.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/message.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::minimize.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/minimize.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::more.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/more.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::mute.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/mute.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::new.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/new.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::next_track.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/next_track.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::notification.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/notification.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::ok.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/ok.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::open.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/open.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::paste.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/paste.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pause.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pause.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::pin.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/pin.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::play.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/play.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::prev_track.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/prev_track.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::print.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/print.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::redo.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/redo.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::refresh.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/refresh.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::reset.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/reset.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::restore.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/restore.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::save.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/save.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::saveas.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/saveas.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::search.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/search.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::settings.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/settings.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::share.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/share.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::star.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/star.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::stop.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/stop.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::undo.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/undo.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::up_solid.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/up_solid.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::upload.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/upload.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::user.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/user.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.normal"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF595959' strokecolor='#FF595959'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.hot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.pushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.focused"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.disabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.selected"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF0078D7' strokecolor='#FF0078D7'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.selectedhot"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF005A9E' strokecolor='#FF005A9E'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.selectedpushed"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FF004578' strokecolor='#FF004578'"));

	node = AddNode(_T("Icon"));
	SetAttr(node, _T("name"), _T("icon::volume.selecteddisabled"));
	SetAttr(node, _T("image"), _T("file='inner::images/icon/volume.svg' fillcolor='#FFCCCCCC' strokecolor='#FFCCCCCC'"));

}

CThemeBlue::~CThemeBlue()
{
}

} // namespace DuiLib
