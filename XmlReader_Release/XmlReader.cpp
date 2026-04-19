#include "XmlReader.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>

// 将 UTF-8 字符串转换为宽字符
static std::wstring Utf8ToWide(const std::string& utf8Str) {
    if (utf8Str.empty()) return std::wstring();

    int size = MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, nullptr, 0);
    std::wstring wstr(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, &wstr[0], size);
    return wstr;
}

XmlReader::XmlReader() : m_doc(nullptr), m_loaded(false) {
    m_doc = new tinyxml2::XMLDocument();
}

XmlReader::~XmlReader() {
    if (m_doc) {
        delete m_doc;
        m_doc = nullptr;
    }
}

bool XmlReader::loadFile(const std::string& filePath) {
    m_loaded = false;
    m_lastError.clear();

    std::string xmlContent;
    if (!readFileToString(filePath, xmlContent)) {
        m_lastError = "无法读取文件: " + filePath;
        return false;
    }

    return loadFromString(xmlContent);
}

bool XmlReader::loadFromString(const std::string& xmlContent) {
    m_loaded = false;
    m_lastError.clear();

    std::string content = xmlContent;

    // 移除 UTF-8 BOM
    if (content.size() >= 3 &&
        (unsigned char)content[0] == 0xEF &&
        (unsigned char)content[1] == 0xBB &&
        (unsigned char)content[2] == 0xBF) {
        content = content.substr(3);
    }

    // 修复 XML 声明位置
    fixXmlDeclaration(content);

    // 解析 XML
    tinyxml2::XMLError result = m_doc->Parse(content.c_str());

    if (result != tinyxml2::XML_SUCCESS) {
        m_lastError = "XML 解析失败: ";
        m_lastError += m_doc->ErrorStr();
        return false;
    }

    m_loaded = true;
    return true;
}

bool XmlReader::isLoaded() const {
    return m_loaded;
}

std::string XmlReader::getRootName() const {
    if (!m_loaded) return "";

    tinyxml2::XMLElement* root = m_doc->RootElement();
    if (!root) return "";

    return root->Name();
}

std::string XmlReader::getRootAttribute(const std::string& attributeName) const {
    if (!m_loaded) return "";

    tinyxml2::XMLElement* root = m_doc->RootElement();
    if (!root) return "";

    const char* value = root->Attribute(attributeName.c_str());
    return value ? value : "";
}

std::map<std::string, std::string> XmlReader::getRootAttributes() const {
    std::map<std::string, std::string> attributes;

    if (!m_loaded) return attributes;

    tinyxml2::XMLElement* root = m_doc->RootElement();
    if (!root) return attributes;

    const tinyxml2::XMLAttribute* attr = root->FirstAttribute();
    while (attr) {
        attributes[attr->Name()] = attr->Value();
        attr = attr->Next();
    }

    return attributes;
}

std::string XmlReader::getElementText(const std::string& path) const {
    if (!m_loaded) return "";

    tinyxml2::XMLElement* element = findElementByPath(path);
    if (!element) return "";

    const char* text = element->GetText();
    return text ? text : "";
}

std::string XmlReader::getElementAttribute(const std::string& path, const std::string& attributeName) const {
    if (!m_loaded) return "";

    tinyxml2::XMLElement* element = findElementByPath(path);
    if (!element) return "";

    const char* value = element->Attribute(attributeName.c_str());
    return value ? value : "";
}

std::vector<tinyxml2::XMLElement*> XmlReader::getChildElements(const std::string& parentPath, const std::string& childName) const {
    std::vector<tinyxml2::XMLElement*> children;

    if (!m_loaded) return children;

    tinyxml2::XMLElement* parent = nullptr;

    if (parentPath.empty()) {
        parent = m_doc->RootElement();
    } else {
        parent = findElementByPath(parentPath);
    }

    if (!parent) return children;

    tinyxml2::XMLElement* child = parent->FirstChildElement(childName.c_str());
    while (child) {
        children.push_back(child);
        child = child->NextSiblingElement(childName.c_str());
    }

    return children;
}

void XmlReader::printStructure() const {
    if (!m_loaded) {
        std::cout << "XML 未加载" << std::endl;
        return;
    }

    tinyxml2::XMLElement* root = m_doc->RootElement();
    if (!root) {
        std::cout << "未找到根元素" << std::endl;
        return;
    }

    std::cout << "=== XML 文档结构 ===" << std::endl;
    printElement(root, 0);
}

void XmlReader::getStatistics(int& elementCount, int& attributeCount) const {
    elementCount = 0;
    attributeCount = 0;

    if (!m_loaded) return;

    tinyxml2::XMLElement* root = m_doc->RootElement();
    if (!root) return;

    countElements(root, elementCount, attributeCount);
}

std::string XmlReader::getLastError() const {
    return m_lastError;
}

tinyxml2::XMLDocument* XmlReader::getDocument() {
    return m_doc;
}

bool XmlReader::readFileToString(const std::string& filePath, std::string& content) {
    std::wstring wPath = Utf8ToWide(filePath);
    std::ifstream file(wPath, std::ios::binary);

    if (!file.is_open()) {
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();
    file.close();

    return true;
}

void XmlReader::fixXmlDeclaration(std::string& xmlContent) {
    size_t xmlDeclPos = xmlContent.find("<?xml");
    if (xmlDeclPos != std::string::npos && xmlDeclPos > 0) {
        size_t xmlDeclEnd = xmlContent.find("?>", xmlDeclPos);
        if (xmlDeclEnd != std::string::npos) {
            xmlDeclEnd += 2;

            std::string xmlDecl = xmlContent.substr(xmlDeclPos, xmlDeclEnd - xmlDeclPos);
            std::string beforeDecl = xmlContent.substr(0, xmlDeclPos);
            std::string afterDecl = xmlContent.substr(xmlDeclEnd);

            xmlContent = xmlDecl + "\n" + beforeDecl + afterDecl;
        }
    }
}

tinyxml2::XMLElement* XmlReader::findElementByPath(const std::string& path) const {
    if (!m_loaded || path.empty()) return nullptr;

    tinyxml2::XMLElement* current = m_doc->RootElement();
    if (!current) return nullptr;

    // 解析路径
    std::string remainPath = path;
    size_t pos = 0;

    while ((pos = remainPath.find('/')) != std::string::npos) {
        std::string nodeName = remainPath.substr(0, pos);
        remainPath = remainPath.substr(pos + 1);

        if (!nodeName.empty()) {
            current = current->FirstChildElement(nodeName.c_str());
            if (!current) return nullptr;
        }
    }

    if (!remainPath.empty()) {
        current = current->FirstChildElement(remainPath.c_str());
    }

    return current;
}

void XmlReader::printElement(tinyxml2::XMLElement* element, int depth) const {
    if (!element) return;

    std::string indent(depth * 2, ' ');

    std::cout << indent << "<" << element->Name();

    const tinyxml2::XMLAttribute* attr = element->FirstAttribute();
    if (attr) {
        std::cout << " ";
        while (attr) {
            std::cout << attr->Name() << "=\"" << attr->Value() << "\"";
            attr = attr->Next();
            if (attr) std::cout << " ";
        }
    }

    tinyxml2::XMLElement* child = element->FirstChildElement();
    const char* text = element->GetText();

    if (!child && !text) {
        std::cout << " />" << std::endl;
    } else {
        std::cout << ">" << std::endl;

        if (text) {
            std::cout << indent << "  " << text << std::endl;
        }

        while (child) {
            printElement(child, depth + 1);
            child = child->NextSiblingElement();
        }

        std::cout << indent << "</" << element->Name() << ">" << std::endl;
    }
}

void XmlReader::countElements(tinyxml2::XMLElement* elem, int& elementCount, int& attributeCount) const {
    if (!elem) return;

    elementCount++;

    const tinyxml2::XMLAttribute* attr = elem->FirstAttribute();
    while (attr) {
        attributeCount++;
        attr = attr->Next();
    }

    tinyxml2::XMLElement* child = elem->FirstChildElement();
    while (child) {
        countElements(child, elementCount, attributeCount);
        child = child->NextSiblingElement();
    }
}
