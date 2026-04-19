# XmlReader - 企业级 XML 文件读取器

一个基于 TinyXML2 的 C++ XML 文件读取器类库，提供简洁易用的面向对象接口。

## 特性

✅ **面向对象设计** - 清晰的类接口，易于集成  
✅ **中文路径支持** - 完美支持包含中文字符的文件路径  
✅ **鲁棒性强** - 自动处理 UTF-8 BOM、XML 声明位置等常见问题  
✅ **通用性好** - 支持任意格式的 XML 文件  
✅ **错误处理完善** - 详细的错误信息反馈  
✅ **企业级代码** - 符合编码规范，包含完整注释  

## 项目结构

```
XmlReader/
├── XmlReader.h          # 接口头文件
├── XmlReader.cpp        # 实现文件
├── exidxmldemo.cpp      # 使用示例
├── tinyxml2.h           # TinyXML2 库头文件
├── tinyxml2.cpp         # TinyXML2 库实现
├── CMakeLists.txt       # CMake 构建配置
└── README.md            # 本文档
```

## 快速开始

### 编译

使用 CMake 编译项目：

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### 基本使用

```cpp
#include "XmlReader.h"
#include <iostream>

int main() {
    // 创建 XmlReader 对象
    XmlReader reader;

    // 加载 XML 文件
    if (!reader.loadFile("example.xml")) {
        std::cout << "错误: " << reader.getLastError() << std::endl;
        return 1;
    }

    // 获取根元素信息
    std::cout << "根元素: " << reader.getRootName() << std::endl;

    // 获取根元素属性
    std::string version = reader.getRootAttribute("version");
    std::cout << "版本: " << version << std::endl;

    // 获取所有根元素属性
    auto attrs = reader.getRootAttributes();
    for (const auto& attr : attrs) {
        std::cout << attr.first << " = " << attr.second << std::endl;
    }

    // 打印 XML 结构
    reader.printStructure();

    return 0;
}
```

## API 文档

### 构造与析构

```cpp
XmlReader();   // 构造函数
~XmlReader();  // 析构函数
```

### 加载 XML

```cpp
// 从文件加载（支持中文路径）
bool loadFile(const std::string& filePath);

// 从字符串加载
bool loadFromString(const std::string& xmlContent);

// 检查是否已加载
bool isLoaded() const;
```

### 访问根元素

```cpp
// 获取根元素名称
std::string getRootName() const;

// 获取根元素单个属性
std::string getRootAttribute(const std::string& attributeName) const;

// 获取根元素所有属性
std::map<std::string, std::string> getRootAttributes() const;
```

### 访问子元素

```cpp
// 根据路径获取元素文本内容
std::string getElementText(const std::string& path) const;

// 根据路径获取元素属性
std::string getElementAttribute(const std::string& path, 
                                const std::string& attributeName) const;

// 获取指定名称的所有子元素
std::vector<tinyxml2::XMLElement*> getChildElements(
    const std::string& parentPath, 
    const std::string& childName) const;
```

### 工具方法

```cpp
// 打印 XML 文档结构
void printStructure() const;

// 获取统计信息
void getStatistics(int& elementCount, int& attributeCount) const;

// 获取最后一次错误信息
std::string getLastError() const;

// 获取原始文档对象（高级用户）
tinyxml2::XMLDocument* getDocument();
```

## 示例程序

项目包含一个完整的示例程序 `exidxmldemo.cpp`，演示了如何使用 XmlReader 类。

### 运行示例

```bash
# 使用默认文件
./exidxmldemo

# 指定 XML 文件
./exidxmldemo path/to/your/file.xml
```

## 技术细节

### 处理的问题

1. **UTF-8 BOM** - 自动检测并移除 UTF-8 BOM 标记
2. **XML 声明位置** - 自动修复 XML 声明不在第一行的问题
3. **中文文件名** - 使用 Windows API 正确处理中文路径
4. **编码问题** - 设置控制台 UTF-8 编码以正确显示中文

### 依赖

- **TinyXML2** - 轻量级 XML 解析库
- **C++11 或更高版本**
- **Windows API** - 用于中文路径支持（Windows 平台）

## 许可证

本项目使用 MIT 许可证。

## 贡献

欢迎提交 Issue 和 Pull Request！

## 联系方式

如有问题或建议，请通过 GitHub Issues 联系。

---

**开发日期**: 2026-04-19  
**版本**: 1.0.0
