#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

struct Lamp {
    cv::RotatedRect rect;
    cv::Point2f center;
    float length;
    float angle;
};

class ArmorDetector {
public:
    ArmorDetector(int thresholdValue = 200,
                  int minLampH = 10, int maxLampH = 100,
                  int minLampW = 2, int maxLampW = 20,
                  int maxAngleDiff = 10, int maxLengthDiff = 10);

    void setHSVParams(int h_min, int h_max, int s_min, int s_max, int v_min, int v_max);
    
    std::vector<Lamp> detectLamps(const cv::Mat& src);
    std::vector<std::vector<cv::Point2f>> matchArmor(const std::vector<Lamp>& lamps);
    
    void drawLamps(cv::Mat& img, const std::vector<Lamp>& lamps);
    void drawArmors(cv::Mat& img, const std::vector<std::vector<cv::Point2f>>& armors);

private:
    int thresholdValue;
    int minLampHeight, maxLampHeight;
    int minLampWidth, maxLampWidth;
    int maxAngleDiff;
    int maxLengthDiff;
    
    int h_min = 80, h_max = 100;
    int s_min = 100, s_max = 255;
    int v_min = 100, v_max = 255;
};