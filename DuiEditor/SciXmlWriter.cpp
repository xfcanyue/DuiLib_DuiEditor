#include "StdAfx.h"
#include "DuiEditor.h"
#include "SciXmlWriter.h"


CSciXmlWriter::CSciXmlWriter(CSciWnd *pSciWnd) : m_pSciWnd(pSciWnd)
{
	m_nBeginPos = 0;
	m_nBeginDepth = 0;
	m_bRootBeginNeedEndLine = FALSE;
	m_bRootEndNeedEndLine = TRUE;
}

CSciXmlWriter::~CSciXmlWriter(void)
{
}

void CSciXmlWriter::InitWriter(int beginPos, int beginDepth, BOOL bRootBeginNeedEndLine, BOOL bRootEndNeedEndLine)
{
	m_strTempBuffer.Empty();
	m_nBeginPos = beginPos;
	m_nBeginDepth = beginDepth;
	m_bRootBeginNeedEndLine = bRootBeginNeedEndLine;
	m_bRootEndNeedEndLine = bRootEndNeedEndLine;
}

const char *CSciXmlWriter::GetOutputBuffer()
{
	return m_strTempBuffer;
}

int CSciXmlWriter::GetOutputLength()
{
	return m_strTempBuffer.GetLength();
}

void CSciXmlWriter::print(CDuiXmlNode node)
{
	if(node)
	{
		if(m_bRootBeginNeedEndLine)
		{
			write("\r\n");
		}
		int pos = m_nBeginPos;
		int depth = m_nBeginDepth;
		node_output(node, node, pos, depth);
	}
	flush();
}

void CSciXmlWriter::write(const char *text)
{
	//m_strTempBuffer += CDuiString((LPCTSTR)(text)).convert_to_utf8();
	m_strTempBuffer += text;
}

void CSciXmlWriter::write(char text)
{
	//m_strTempBuffer += CDuiString((LPCTSTR)(&text)).convert_to_utf8();
	m_strTempBuffer += text;
}

void CSciXmlWriter::writeEndLine()
{
	write("\r\n");
}

void CSciXmlWriter::flush()
{
	if(m_pSciWnd && !m_strTempBuffer.IsEmpty())
	{
		//InsertMsg(CDuiString(CDuiStringUtf8((LPCSTR)(m_strTempBuffer))));
		m_pSciWnd->sci_InsertText(m_nBeginPos, (const char *)m_strTempBuffer);
		//m_pSciWnd->SendEditor(SCI_APPENDTEXT, m_strTempBuffer.GetLength(), (LPARAM)(const char *)m_strTempBuffer);
		//m_strTempBuffer.Empty();
	}
}

void CSciXmlWriter::node_output(CDuiXmlNode root, CDuiXmlNode node, int &pos, int &depth)
{	
	//递归打印xml其实效率很渣，但是，好在我们不需要这个类打印整个文档。
	CDuiXmlNode nodeParent = node.parent();

	xml_node_type_ui ndtype = node.type();
	switch (ndtype)
	{
	case ui_node_document:
		for(CDuiXmlNode nodeChild=node.first_child(); nodeChild; nodeChild=nodeChild.next_sibling())
		{
			node_output(root, nodeChild, pos, depth);
		}
		break;

	case ui_node_pcdata:
		break;

	case ui_node_cdata:
		break;

	case ui_node_comment:
		text_output_indent(depth);
		node.set_open_start_pos(GetCurPos());

		write("<!--");
		write(CDuiStringUtf8((node.value())));
		write("-->");

		node.set_open_end_pos(GetCurPos());
		writeEndLine();
		break;

	case ui_node_pi:
		break;

	case ui_node_declaration:
		write("<?");
		write(CDuiStringUtf8((node.name())));
		node_output_all_attributes(node);
		write("?>");
		writeEndLine();
		break;

	case ui_node_doctype:
		write("<!DOCTYPE");
		if (!node.value().IsEmpty())
		{
			write(' ');
			write(CDuiStringUtf8((node.value())));
		}
		write('>');
		break;

	case ui_node_element:
		text_output_indent(depth);
		node.set_open_start_pos(GetCurPos());

		//打印<NodeName 
		write("<");
		write(CDuiStringUtf8((node.name())));

		//打印属性
		node_output_all_attributes(node);

		//打印 ...>
		if(!node.first_child()) write(" />");
		else write(">");

		node.set_open_end_pos(GetCurPos());

		//如果有子项, 说明需要闭包, 直接换行。 否则判断是不是根节点，是不是需要换行
		if(node.first_child())
			writeEndLine();
		else
		{
			if(node == root)
			{
				if(m_bRootEndNeedEndLine) writeEndLine();
			}
			else 
				writeEndLine();
		}


		depth++;
		for(CDuiXmlNode nodeChild=node.first_child(); nodeChild; nodeChild=nodeChild.next_sibling())
		{
			node_output(root, nodeChild, pos, depth);
		}
		depth--;

		//打印</NodeName>
		if(node.first_child())
		{
			text_output_indent(depth);
			node_output_close(node);
			if(node == root)
			{
				if(m_bRootEndNeedEndLine) writeEndLine();
			}
			else 
				writeEndLine();
		}

		break;

	default:
		assert(!"Invalid node type");
	}		

}

void CSciXmlWriter::node_output_attribute(CDuiXmlAttribute attr)
{
	attr.set_name_start_pos(GetCurPos());
	write(CDuiStringUtf8((attr.name())));
	attr.set_name_end_pos(GetCurPos());

	write("=\"");

	attr.set_value_start_pos(GetCurPos());
	text_output(CDuiStringUtf8((attr.value()))); 
	attr.set_value_end_pos(GetCurPos());

	write("\"");
}

void CSciXmlWriter::node_output_all_attributes(CDuiXmlNode node)
{
	for (CDuiXmlAttribute a = node.first_attribute(); a; a = a.next_attribute())
	{
		write(' ');
		node_output_attribute(a);
	}
}

void CSciXmlWriter::node_output_close(CDuiXmlNode node)
{
	node.set_close_start_pos(GetCurPos());

	write("</");
	write(CDuiStringUtf8((node.name())));
	write(">");

	node.set_close_end_pos(GetCurPos());
}

void CSciXmlWriter::text_output(const char * text)
{
	const char * s = text;

	//检查是否有转义字符
	BOOL IsEscapeChar = FALSE;
	while (*s)
	{
		switch (*s)
		{
		case 0: break;
		case '&':
			IsEscapeChar = TRUE;
			break;
		case '<':
			IsEscapeChar = TRUE;
			break;
		case '>':
			IsEscapeChar = TRUE;
			break;
		case '"':
			IsEscapeChar = TRUE;
			break;
		default:
			break;
		}

		if(IsEscapeChar)
			break;

		++s;
	}

	if(!IsEscapeChar)
	{
		write(text);
		return;
	}

	s = text;
	while (*s)
	{
		switch (*s)
		{
		case 0: break;
		case '&':
			write("&amp;");
			++s;
			break;
		case '<':
			write("&lt;");
			++s;
			break;
		case '>':
			write("&gt;");
			++s;
			break;
		case '"':
			write("&quot;");
			++s;
			break;
		default: 
			write(*s);
			++s;
			break;
		}
	}
}

void CSciXmlWriter::text_output(CStringA &strRet, const char * text)
{
	strRet.Empty();

	const char * s = text;

	//检查是否有转义字符
	BOOL IsEscapeChar = FALSE;
	while (*s)
	{
		switch (*s)
		{
		case 0: break;
		case '&':
			IsEscapeChar = TRUE;
			break;
		case '<':
			IsEscapeChar = TRUE;
			break;
		case '>':
			IsEscapeChar = TRUE;
			break;
		case '"':
			IsEscapeChar = TRUE;
			break;
		default:
			break;
		}

		if(IsEscapeChar)
			break;

		++s;
	}

	if(!IsEscapeChar)
	{
		strRet = text;
		return;
	}

	s = text;
	while (*s)
	{
		switch (*s)
		{
		case 0: break;
		case '&':
			strRet += "&amp;";
			++s;
			break;
		case '<':
			strRet += "&lt;";
			++s;
			break;
		case '>':
			strRet += "&gt;";
			++s;
			break;
		case '"':
			strRet += "&quot;";
			++s;
			break;
		default: 
			strRet += *s;
			++s;
			break;
		}
	}
}

void CSciXmlWriter::text_output_indent(int depth)
{
	for (int i=0; i<depth; i++)
	{
		write('\t');
	}
}

//////////////////////////////////////////////////////////////////////////
int  CSciXmlWriter::GetPosEndLinePosition(int pos)
{
	return m_pSciWnd->sci_GetLineEndPosition(m_pSciWnd->sci_LineFromPosition(pos));
}

bool CSciXmlWriter::IsEndline(int pos)
{
	return m_pSciWnd->sci_GetCharAt(pos == '\r') && m_pSciWnd->sci_GetCharAt(pos+1) == '\n';
}

bool CSciXmlWriter::IsWhiteSpace(char ch)
{
	return ch == '\t' || ch == 0x20;
}

bool CSciXmlWriter::IsEndDoc(char ch)
{
	return ch == 0;
}
//////////////////////////////////////////////////////////////////////////
void CSciXmlWriter::AddNode(CDuiXmlNode node)
{
	CSciWnd &sci = *m_pSciWnd;

	int pos = -1;
	int depth = 0;
	CDuiXmlNode nodeParent = node.parent();
	if(nodeParent)
	{
		//找到父亲的depth
		int open_start = nodeParent.get_open_start_pos();
		int linepos = sci.sci_PositionFromLine(sci.sci_LineFromPosition(open_start));
		depth = open_start - linepos; //深度是父亲的++

		//父节点只有一个刚刚插入的子节点，那么，父节点需要改成这个模式 <NodeName>.....</NodeName>
		if(nodeParent.first_child() == nodeParent.last_child())
		{
			//如果本身是否已经有 </NodeName>
			if(nodeParent.get_close_start_pos() < 0 && nodeParent.get_close_end_pos() < 0)
			{
				int parent_offset = 0;
				int posx = nodeParent.get_open_end_pos();
				//删除 />
				sci.sci_DeleteRange(posx - 2, 2);
				parent_offset -= 2;
				posx -= 2;
			
				InitWriter(posx);
				write('>');
				nodeParent.set_open_end_pos(GetCurPos());
				writeEndLine();
				text_output_indent(depth);
				node_output_close(nodeParent);
				AdjustElseNodePos(nodeParent, GetStartPos(), GetOffset() + parent_offset);
				flush();

				pos = nodeParent.get_open_end_pos();
			}
			else
			{
				pos = nodeParent.get_open_end_pos();
			}
		}
		else if(node.previous_sibling())
		{
			CDuiXmlNode nodeprev = node.previous_sibling();
			if(nodeprev.get_close_end_pos() >= 0)
				pos = nodeprev.get_close_end_pos();
			else
				pos = nodeprev.get_open_end_pos();
		}
		else
		{
			pos = nodeParent.get_open_end_pos();
		}
	}
	
	//按照手工输入的习惯，我们一般是在行尾输入回车，然后输入文字。
	//结果是，上一行的换行符号是新输入的，原来的换行符号跑到了下一行
	//按照这样的模式进行
	//并且忽略掉多余的空格再进行换行   
	//while (IsWhiteSpace(sci.sci_GetCharAt(pos))) pos++;

	InitWriter(pos, depth+1, TRUE, FALSE);
	print(node);

	//调整后面的pos
	AdjustElseNodePos(node, GetStartPos(), GetOffset());
}

void CSciXmlWriter::DeleteNode(CDuiXmlNode node)
{
	//删除上一行的换行符号，保留删除行的换行符号
	CSciWnd &sci = *m_pSciWnd;

	//父节点只有这么一个子节点，删除之后，父节点需要改成这个模式 <NodeName />
	CDuiXmlNode nodeParent = node.parent();
	if(nodeParent && nodeParent.first_child() == nodeParent.last_child())
	{
		int start = nodeParent.get_open_end_pos() -1;
		int end = nodeParent.get_close_end_pos();

		sci.sci_DeleteRange(start, end-start);
		
		InitWriter(start);
		if(nodeParent.first_attribute())
			write("/>");
		else
			write(" />");

		nodeParent.set_open_end_pos(GetCurPos());
		nodeParent.set_close_start_pos(-1);
		nodeParent.set_close_end_pos(-1);
		AdjustElseNodePos(nodeParent, start, start - end + GetOffset());
		flush();
	}
	else
	{
		int start = 0;
		int end = 0;
		if(node.previous_sibling())
		{
			CDuiXmlNode nodeprev = node.previous_sibling();
			start = nodeprev.get_open_end_pos();
			if(nodeprev.get_close_end_pos() >= 0)
			{
				start = nodeprev.get_close_end_pos();
			}

			end = node.get_open_end_pos();
			if(node.get_close_end_pos() >= 0)
			{
				end = node.get_close_end_pos();
			}

			sci.sci_DeleteRange(start, end-start);
			AdjustElseNodePos(node, start, start - end);
		}
		else
		{		
			if(nodeParent)
			{
				start = nodeParent.get_open_end_pos();
			}
			else
			{
				start = node.get_open_start_pos();
			}
			end = node.get_open_end_pos();
			if(node.get_close_end_pos() >= 0)
			{
				end = node.get_close_end_pos();
			}

			sci.sci_DeleteRange(start, end-start);
			AdjustElseNodePos(node, start, start - end);
		}
		flush();
	}
}

void CSciXmlWriter::AdjustElseNodePos(CDuiXmlNode node1, int pos, int offset)
{
	//简单粗暴，遍历整个文档去更新POS, 以后得优化
	CDuiXmlNode root = node1.root();
	CDuiXmlNode node = root;
	do 
	{
		if(node.type() == ui_node_document)
		{
			node = node.first_child();
			continue;
		}
		else
		{
			if(node != node1)
			{
				if(pos < node.get_open_start_pos())
					node.set_open_start_pos(node.get_open_start_pos() + offset);
				if(pos < node.get_open_end_pos())
					node.set_open_end_pos(node.get_open_end_pos() + offset);

				if(pos < node.get_close_start_pos())
					node.set_close_start_pos(node.get_close_start_pos() + offset);
				if(pos < node.get_close_end_pos())
					node.set_close_end_pos(node.get_close_end_pos() + offset);

				for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
				{
					if(pos < attr.get_name_start_pos())
						attr.set_name_start_pos(attr.get_name_start_pos() + offset);
					if(pos < attr.get_name_end_pos())
						attr.set_name_end_pos(attr.get_name_end_pos() + offset);

					if(pos < attr.get_value_start_pos())
						attr.set_value_start_pos(attr.get_value_start_pos() + offset);
					if(pos < attr.get_value_end_pos())
						attr.set_value_end_pos(attr.get_value_end_pos() + offset);
				}
			}

			if(node.first_child())
			{
				node = node.first_child();
				continue;
			}
		}

		while (node != root)
		{
			if(node.next_sibling())
			{
				node = node.next_sibling();
				break;
			}
			node = node.parent();
		}
	} while (node != root);
}

void CSciXmlWriter::AdjustElseAttributesPos(CDuiXmlNode node, CDuiXmlAttribute attr1, int pos, int offset)
{
	node.set_open_end_pos(node.get_open_end_pos() + offset);
	if(pos < node.get_close_start_pos())
		node.set_close_start_pos(node.get_close_start_pos() + offset);
	if(pos < node.get_close_end_pos())
		node.set_close_end_pos(node.get_close_end_pos() + offset);

	for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
	{
		if(attr == attr1)
			continue;

		if(pos < attr.get_name_start_pos())
			attr.set_name_start_pos(attr.get_name_start_pos() + offset);
		if(pos < attr.get_name_end_pos())
			attr.set_name_end_pos(attr.get_name_end_pos() + offset);

		if(pos < attr.get_value_start_pos())
			attr.set_value_start_pos(attr.get_value_start_pos() + offset);
		if(pos < attr.get_value_end_pos())
			attr.set_value_end_pos(attr.get_value_end_pos() + offset);
	}
}

void CSciXmlWriter::AddAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	//已经存在的attr，修改
	if(attr.get_name_start_pos() >= 0) 
		return ModifyAttribute(node, attr);

	CSciWnd &sci = *m_pSciWnd;

	//如果有前一个，attr，在它后面插入
	CDuiXmlAttribute attrprev = attr.previous_attribute();
	if(attrprev)
	{
		InitWriter(attrprev.get_value_end_pos() + 1);
		write(' ');

		//格式化属性
		node_output_attribute(attr);

		AdjustElseAttributesPos(node, attr, GetStartPos(), GetOffset());
		AdjustElseNodePos(node, GetStartPos(), GetOffset());
		flush();
	}
	else //没有前一个attr，在node后面直接插入
	{
		int pos = node.get_open_start_pos();
		pos += CDuiStringUtf8((node.name())).GetLength() + 1;

		//格式化属性
		InitWriter(pos);
		write(' ');
		node_output_attribute(attr);
		AdjustElseAttributesPos(node, attr, GetStartPos(), GetOffset());
		AdjustElseNodePos(node, GetStartPos(), GetOffset());
		flush();
	}	
}

void CSciXmlWriter::ModifyAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	CSciWnd &sci = *m_pSciWnd;
	
	//先删除，再添加好像会变成两个 undo 事件
// 	int start = attr.get_value_start_pos();
// 	int end = attr.get_value_end_pos();
// 	sci.sci_DeleteRange(start, end-start);
// 
// 	InitWriter(start);
// 	text_output(CDuiStringUtf8((attr.value())));
// 
// 	attr.set_value_end_pos(GetCurPos());
// 	int offset = GetOffset() - (end - start);
// 	if(offset != 0)
// 	{
// 		AdjustElseAttributesPos(node, attr, GetStartPos(), offset);
// 		AdjustElseNodePos(node, GetStartPos(), offset);
// 	}
// 	flush();
	

	//////////////////////////////////////////////////////////////////////////
	//改成直接替换

	int start = attr.get_value_start_pos();
	int end = attr.get_value_end_pos();

	CStringA strRet;
	text_output(strRet, CDuiStringUtf8((attr.value())));

	sci.sci_SetTargetStart(start);
	sci.sci_SetTargetEnd(end);
	sci.sci_ReplaceTarget(-1, strRet);
	sci.sci_GoToPos(start + strRet.GetLength());

	attr.set_value_end_pos(start + strRet.GetLength());
	int offset = strRet.GetLength() - (end - start);
	if(offset != 0)
	{
		AdjustElseAttributesPos(node, attr, start, offset);
		AdjustElseNodePos(node, start, offset);
	}
}

void CSciXmlWriter::DeleteAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	CSciWnd &sci = *m_pSciWnd;

	if(attr.get_name_start_pos() < 0 || attr.get_value_end_pos() < 0)
		return;

	int start = attr.get_name_start_pos() - 1;
	int end = attr.get_value_end_pos() + 1;
	sci.sci_DeleteRange(start, end-start);

	AdjustElseAttributesPos(node, attr, start, start-end);
	AdjustElseNodePos(node, start, start-end);
	flush();
}
