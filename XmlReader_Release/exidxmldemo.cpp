#include "XmlReader.h"
#include <iostream>
#include <windows.h>
#include <vector>
#include <fstream>

// 将 UTF-8 字符串转换为宽字符（用于文件检查）
static std::wstring Utf8ToWide(const std::string& utf8Str) {
    if (utf8Str.empty()) return std::wstring();

    int size = MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, nullptr, 0);
    std::wstring wstr(size, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8Str.c_str(), -1, &wstr[0], size);
    return wstr;
}

int main(int argc, char* argv[]) {
    // 设置控制台为 UTF-8 编码以正确显示中文
    SetConsoleOutputCP(CP_UTF8);

    std::string xmlPath;

    // 支持命令行参数指定文件路径
    if (argc > 1) {
        xmlPath = argv[1];
    } else {
        // 默认文件路径 - 尝试多个可能的位置
        std::vector<std::string> possiblePaths = {
            "示例算法模块参数文件.xml",
            "../示例算法模块参数文件.xml",
            "../../示例算法模块参数文件.xml",
            "E:\\QtWidgetsApplication1\\APPone\\示例算法模块参数文件.xml"
        };

        // 尝试找到存在的文件
        bool found = false;
        for (const auto& path : possiblePaths) {
            std::wstring wPath = Utf8ToWide(path);
            std::ifstream testFile(wPath);
            if (testFile.good()) {
                xmlPath = path;
                found = true;
                testFile.close();
                break;
            }
        }

        if (!found) {
            std::cout << "错误: 在以下位置均未找到默认 XML 文件:" << std::endl;
            for (const auto& path : possiblePaths) {
                std::cout << "  - " << path << std::endl;
            }
            std::cout << "\n请使用命令行参数指定文件路径:" << std::endl;
            std::cout << "  exidxmldemo.exe <xml文件路径>" << std::endl;
            return 1;
        }
    }

    std::cout << "=== XML 文件读取器 ===" << std::endl;
    std::cout << "文件路径: " << xmlPath << std::endl;
    std::cout << std::endl;

    // 创建 XmlReader 对象
    XmlReader reader;

    // 加载 XML 文件
    if (!reader.loadFile(xmlPath)) {
        std::cout << "错误: " << reader.getLastError() << std::endl;
        return 1;
    }

    std::cout << "XML 文件加载成功！" << std::endl;
    std::cout << std::endl;

    // 获取根元素信息
    std::cout << "=== 根元素信息 ===" << std::endl;
    std::cout << "根元素名称: " << reader.getRootName() << std::endl;

    // 获取根元素的所有属性
    auto rootAttrs = reader.getRootAttributes();
    if (!rootAttrs.empty()) {
        std::cout << "根元素属性:" << std::endl;
        for (const auto& attr : rootAttrs) {
            std::cout << "  " << attr.first << " = " << attr.second << std::endl;
        }
    }
    std::cout << std::endl;

    // 获取统计信息
    int elementCount = 0, attributeCount = 0;
    reader.getStatistics(elementCount, attributeCount);
    std::cout << "=== 文档统计 ===" << std::endl;
    std::cout << "元素总数: " << elementCount << std::endl;
    std::cout << "属性总数: " << attributeCount << std::endl;
    std::cout << std::endl;

    // 打印完整的 XML 结构
    reader.printStructure();
    std::cout << std::endl;

    // 示例：如果是算法配置文件，演示如何访问特定数据
    if (reader.getRootName() == "AlgorithmConfig") {
        std::cout << "=== 算法配置详细信息 ===" << std::endl;
        std::cout << "类名: " << reader.getRootAttribute("className") << std::endl;
        std::cout << "描述: " << reader.getRootAttribute("description") << std::endl;
        std::cout << "作者: " << reader.getRootAttribute("author") << std::endl;
        std::cout << "版本: " << reader.getRootAttribute("version") << std::endl;
        std::cout << "日期: " << reader.getRootAttribute("date") << std::endl;
        std::cout << std::endl;

        // 获取所有 Scenario 子元素
        auto scenarios = reader.getChildElements("", "Scenario");
        std::cout << "场景数量: " << scenarios.size() << std::endl;
        std::cout << std::endl;

        for (size_t i = 0; i < scenarios.size(); i++) {
            auto scenario = scenarios[i];
            const char* name = scenario->Attribute("name");
            const char* desc = scenario->Attribute("description");

            std::cout << "场景 " << (i + 1) << ": " << (name ? name : "N/A") << std::endl;
            std::cout << "  描述: " << (desc ? desc : "N/A") << std::endl;

            // 统计该场景下的参数数量
            int paramCount = 0;
            tinyxml2::XMLElement* param = scenario->FirstChildElement("Parameter");
            while (param) {
                paramCount++;
                param = param->NextSiblingElement("Parameter");
            }
            std::cout << "  参数数量: " << paramCount << std::endl;
            std::cout << std::endl;
        }
    }

    std::cout << "处理完成！" << std::endl;

    return 0;
}
