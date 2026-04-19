#ifndef XMLREADER_H
#define XMLREADER_H

#include "tinyxml2.h"
#include <string>
#include <vector>
#include <map>

/**
 * @brief XML 文件读取器类
 * @description 提供 XML 文件的读取、解析和访问功能
 */
class XmlReader {
public:
    XmlReader();
    ~XmlReader();

    /**
     * @brief 加载 XML 文件
     * @param filePath 文件路径（支持中文路径）
     * @return 成功返回 true，失败返回 false
     */
    bool loadFile(const std::string& filePath);

    /**
     * @brief 从字符串加载 XML 内容
     * @param xmlContent XML 内容字符串
     * @return 成功返回 true，失败返回 false
     */
    bool loadFromString(const std::string& xmlContent);

    /**
     * @brief 检查是否已成功加载 XML
     * @return 已加载返回 true，否则返回 false
     */
    bool isLoaded() const;

    /**
     * @brief 获取根元素名称
     * @return 根元素名称，如果未加载返回空字符串
     */
    std::string getRootName() const;

    /**
     * @brief 获取根元素的属性值
     * @param attributeName 属性名称
     * @return 属性值，如果不存在返回空字符串
     */
    std::string getRootAttribute(const std::string& attributeName) const;

    /**
     * @brief 获取根元素的所有属性
     * @return 属性名-值映射表
     */
    std::map<std::string, std::string> getRootAttributes() const;

    /**
     * @brief 获取指定路径的元素文本内容
     * @param path 元素路径，例如 "root/child/element"
     * @return 元素文本内容，如果不存在返回空字符串
     */
    std::string getElementText(const std::string& path) const;

    /**
     * @brief 获取指定路径的元素属性值
     * @param path 元素路径
     * @param attributeName 属性名称
     * @return 属性值，如果不存在返回空字符串
     */
    std::string getElementAttribute(const std::string& path, const std::string& attributeName) const;

    /**
     * @brief 获取所有指定名称的子元素
     * @param parentPath 父元素路径（空字符串表示从根元素开始）
     * @param childName 子元素名称
     * @return 子元素指针列表
     */
    std::vector<tinyxml2::XMLElement*> getChildElements(const std::string& parentPath, const std::string& childName) const;

    /**
     * @brief 打印 XML 文档结构到控制台
     */
    void printStructure() const;

    /**
     * @brief 获取 XML 文档统计信息
     * @param elementCount 输出参数：元素总数
     * @param attributeCount 输出参数：属性总数
     */
    void getStatistics(int& elementCount, int& attributeCount) const;

    /**
     * @brief 获取最后一次错误信息
     * @return 错误信息字符串
     */
    std::string getLastError() const;

    /**
     * @brief 获取原始 XML 文档对象（高级用户使用）
     * @return XML 文档指针
     */
    tinyxml2::XMLDocument* getDocument();

private:
    tinyxml2::XMLDocument* m_doc;
    std::string m_lastError;
    bool m_loaded;

    /**
     * @brief 读取文件内容到字符串（支持中文路径）
     */
    bool readFileToString(const std::string& filePath, std::string& content);

    /**
     * @brief 修复 XML 声明位置
     */
    void fixXmlDeclaration(std::string& xmlContent);

    /**
     * @brief 根据路径查找元素
     */
    tinyxml2::XMLElement* findElementByPath(const std::string& path) const;

    /**
     * @brief 递归打印元素
     */
    void printElement(tinyxml2::XMLElement* element, int depth) const;

    /**
     * @brief 递归统计元素和属性
     */
    void countElements(tinyxml2::XMLElement* elem, int& elementCount, int& attributeCount) const;
};

#endif // XMLREADER_H
