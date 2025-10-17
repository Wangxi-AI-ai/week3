# ArmorDetector - 静态装甲板识别

基于 OpenCV 的 C++ 装甲板识别项目，专门用于检测青绿色灯条形成的装甲板。

## 项目特点

- 使用 HSV 颜色空间进行青绿色灯条检测
- 基于轮廓分析和几何特征的装甲板匹配  
- 完整的可视化输出（灯条、装甲板、角点）
- 简单的单文件检测接口

## 项目结构

```
ArmorDetector/
├── CMakeLists.txt
├── README.md
└── src/
    ├── ArmorDetector.h
    ├── ArmorDetector.cpp
    └── main.cpp
```

## 依赖

- OpenCV 4.x
- C++17
- CMake 3.10+

## 编译和运行

### 编译项目
```bash
mkdir build
cd build
cmake ..
make
```

### 使用方法

**检测单张图片：**
```bash
./armor_detector path/to/your/image.jpg
```

**指定输出路径：**
```bash
./armor_detector input.jpg output.jpg
```

**测试模式（自动检测当前目录图片）：**
```bash
./armor_detector --test
```

## 输出说明

- 🔵 蓝色框：检测到的灯条
- 🟢 绿色框：匹配的装甲板  
- 🟠 橙色点：装甲板角点
- 🔵 蓝色点：装甲板中心

## 参数调整

在 `src/main.cpp` 中修改这些参数来适应不同的图片条件：

```cpp
ArmorDetector detector(200, 15, 150, 3, 25, 15, 20);
detector.setHSVParams(80, 100, 100, 255, 100, 255);
```

## 许可证

MIT License