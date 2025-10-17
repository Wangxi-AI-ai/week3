#include "ArmorDetector.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

using namespace cv;
using namespace std;

void printUsage() {
    cout << "Armor Detector - Static Armor Plate Detection" << endl;
    cout << "Usage:" << endl;
    cout << "  Single image: ./armor_detector <image_path>" << endl;
    cout << "  With output:  ./armor_detector <image_path> <output_path>" << endl;
    cout << "  Test mode:    ./armor_detector --test" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  ./armor_detector test_image.jpg" << endl;
    cout << "  ./armor_detector input.jpg result.jpg" << endl;
}

int processSingleImage(const string& inputPath, const string& outputPath) {
    Mat img = imread(inputPath);
    if (img.empty()) {
        cout << "Error: Could not load image: " << inputPath << endl;
        return -1;
    }

    cout << "=== Armor Detection ===" << endl;
    cout << "Input: " << inputPath << endl;
    cout << "Image size: " << img.cols << " x " << img.rows << endl;

    // 创建检测器
    ArmorDetector detector(200, 15, 150, 3, 25, 15, 20);
    detector.setHSVParams(80, 100, 100, 255, 100, 255);

    // 执行检测
    auto lamps = detector.detectLamps(img);
    auto armors = detector.matchArmor(lamps);

    cout << "Detection Results:" << endl;
    cout << "  Lamps detected: " << lamps.size() << endl;
    cout << "  Armors matched: " << armors.size() << endl;

    // 创建可视化结果
    Mat result = img.clone();
    detector.drawLamps(result, lamps);
    detector.drawArmors(result, armors);
    
    // 添加信息文字
    string info = "Lamps: " + to_string(lamps.size()) + " Armors: " + to_string(armors.size());
    putText(result, info, Point(10, 30), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 255), 2);
    
    string legend = "Blue: Lamps, Green: Armors, Orange: Corners";
    putText(result, legend, Point(10, 60), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);

    // 保存结果
    if (imwrite(outputPath, result)) {
        cout << "Output: " << outputPath << endl;
        cout << "Successfully saved detection result!" << endl;
    } else {
        cout << "Error: Failed to save result to: " << outputPath << endl;
        return -1;
    }

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printUsage();
        return -1;
    }

    string inputPath, outputPath;

    if (string(argv[1]) == "--test") {
        cout << "Test mode: Looking for images in current directory..." << endl;
        vector<string> testImages;
        
        for (const auto& entry : fs::directory_iterator(".")) {
            if (entry.is_regular_file()) {
                string ext = entry.path().extension().string();
                transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
                if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".bmp") {
                    testImages.push_back(entry.path().string());
                }
            }
        }
        
        if (testImages.empty()) {
            cout << "No test images found in current directory." << endl;
            return -1;
        }
        
        inputPath = testImages[0];
        outputPath = "detection_result.jpg";
        cout << "Found test image: " << inputPath << endl;
        
    } else {
        inputPath = argv[1];
        outputPath = (argc >= 3) ? argv[2] : "detection_result.jpg";
    }

    return processSingleImage(inputPath, outputPath);
}