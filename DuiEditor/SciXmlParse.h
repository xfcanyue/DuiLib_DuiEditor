#pragma once

class CUIManager;
class CSciXmlParse
{
public:
	CSciXmlParse(void);
	~CSciXmlParse(void);

	void Parse(CDuiXmlNode doc, CDuiXmlNode xml);
	
protected:
	void ParseNode(CDuiXmlNode node1, CDuiXmlNode node2);
	void ParseChildren(CDuiXmlNode nodeParent1, CDuiXmlNode nodeParent2);
	void ParseAttributes(CDuiXmlNode node1, CDuiXmlNode node2, CDuiXmlAttribute attr1, CDuiXmlAttribute attr2);
	BOOL CompareNodeName(CDuiXmlNode node1, CDuiXmlNode node2);
	BOOL CompareAttrName(CDuiXmlAttribute attr1, CDuiXmlAttribute attr2);
	BOOL CompareAttrValue(CDuiXmlAttribute attr1, CDuiXmlAttribute attr2);
	BOOL CompareNodeAttributes(CDuiXmlNode node1, CDuiXmlNode node2);

	void AddControl(CDuiXmlNode node, CDuiXmlNode nodeSample);
	void DeleteControl(CDuiXmlNode node);
	void AddControlAttribute(CDuiXmlNode node, CDuiXmlAttribute attr);
	void DeleteControlAttribute(CDuiXmlNode node, CDuiXmlAttribute attr);

	void AddUIFont(CDuiXmlNode node, CDuiXmlNode nodeSample);
	void DeleteUIFont(CDuiXmlNode node);
	void ParseUIFontAttribute(CDuiXmlNode node, CDuiXmlNode nodeSample);
	
	void AddUIDefault(CDuiXmlNode node, CDuiXmlNode nodeSample);
	void DeleteUIDefault(CDuiXmlNode node);
	void ParseUIDefaultAttribute(CDuiXmlNode node, CDuiXmlNode nodeSample);

	void AddUIStyle(CDuiXmlNode node, CDuiXmlNode nodeSample);
	void DeleteUIStyle(CDuiXmlNode node);
	void ParseUIStyleAttribute(CDuiXmlNode node, CDuiXmlNode nodeSample);
private:
	CDuiXmlNode src;
	CDuiXmlNode dest;

public:
	CUIManager *GetUIManager() const { return m_pUIManager; }
	void SetUIManager(CUIManager *pManager) { m_pUIManager = pManager; }
private:
	CUIManager *m_pUIManager;
};

