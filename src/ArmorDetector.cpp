#include "ArmorDetector.h"
#include <algorithm>
#include <iostream>

using namespace cv;
using namespace std;

ArmorDetector::ArmorDetector(int tVal, int minH, int maxH, int minW, int maxW, int angleDiff, int lengthDiff) {
    thresholdValue = tVal;
    minLampHeight = minH; 
    maxLampHeight = maxH;
    minLampWidth = minW; 
    maxLampWidth = maxW;
    maxAngleDiff = angleDiff; 
    maxLengthDiff = lengthDiff;
}

void ArmorDetector::setHSVParams(int h_min, int h_max, int s_min, int s_max, int v_min, int v_max) {
    this->h_min = h_min;
    this->h_max = h_max;
    this->s_min = s_min;
    this->s_max = s_max;
    this->v_min = v_min;
    this->v_max = v_max;
}

vector<Lamp> ArmorDetector::detectLamps(const Mat& src) {
    Mat hsv, mask;
    cvtColor(src, hsv, COLOR_BGR2HSV);

    Scalar lower(h_min, s_min, v_min);
    Scalar upper(h_max, s_max, v_max);
    inRange(hsv, lower, upper, mask);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);
    morphologyEx(mask, mask, MORPH_OPEN, kernel);

    vector<vector<Point>> contours;
    findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    vector<Lamp> lamps;
    for (auto &contour : contours) {
        if (contour.size() < 5) continue;

        RotatedRect rRect = minAreaRect(contour);
        float width = rRect.size.width;
        float height = rRect.size.height;
        
        if (height < width) {
            swap(width, height);
            rRect.angle += 90.0f;
        }

        if (height > minLampHeight && height < maxLampHeight &&
            width > minLampWidth && width < maxLampWidth) {
            Lamp lamp;
            lamp.rect = rRect;
            lamp.center = rRect.center;
            lamp.length = height;
            lamp.angle = rRect.angle;
            lamps.push_back(lamp);
        }
    }
    return lamps;
}

vector<vector<Point2f>> ArmorDetector::matchArmor(const vector<Lamp>& lamps) {
    vector<vector<Point2f>> armors;

    for (size_t i = 0; i < lamps.size(); i++) {
        for (size_t j = i + 1; j < lamps.size(); j++) {
            const Lamp& lamp1 = lamps[i];
            const Lamp& lamp2 = lamps[j];
            
            if (abs(lamp1.length - lamp2.length) > maxLengthDiff) 
                continue;
                
            float angleDiff = abs(lamp1.angle - lamp2.angle);
            if (angleDiff > maxAngleDiff && angleDiff < (180 - maxAngleDiff)) 
                continue;
            
            if (abs(lamp1.center.y - lamp2.center.y) > lamp1.length * 0.7f) 
                continue;
                
            float distance = norm(lamp1.center - lamp2.center);
            if (distance < lamp1.length * 0.5f || distance > lamp1.length * 4.0f) 
                continue;

            Lamp left = lamp1.center.x < lamp2.center.x ? lamp1 : lamp2;
            Lamp right = lamp1.center.x < lamp2.center.x ? lamp2 : lamp1;

            // 获取灯条矩形的四个角点
            Point2f leftPts[4], rightPts[4];
            left.rect.points(leftPts);
            right.rect.points(rightPts);

            // 按Y坐标排序找到上下边界
            auto cmpY = [](Point2f a, Point2f b){ return a.y < b.y; };
            sort(leftPts, leftPts + 4, cmpY);
            sort(rightPts, rightPts + 4, cmpY);

            // 构建装甲板的四个角点 - 正确的方向：在两个灯条之间
            vector<Point2f> armorPts(4);
            
            // 计算扩展量，让装甲板更高
            float heightExtension = left.length * 0.3f; // 扩展灯条长度的30%
            
            // 左上角：左灯条上边界向右上方扩展（朝向另一个灯条）
            armorPts[0] = Point2f(leftPts[0].x + heightExtension, 
                                 leftPts[0].y - heightExtension);
            // 左下角：左灯条下边界向右下方扩展  
            armorPts[1] = Point2f(leftPts[3].x + heightExtension,
                                 leftPts[3].y + heightExtension);
            // 右下角：右灯条下边界向左下方扩展
            armorPts[2] = Point2f(rightPts[3].x - heightExtension,
                                 rightPts[3].y + heightExtension);
            // 右上角：右灯条上边界向左上方扩展
            armorPts[3] = Point2f(rightPts[0].x - heightExtension,
                                 rightPts[0].y - heightExtension);

            armors.push_back(armorPts);
        }
    }
    return armors;
}

void ArmorDetector::drawLamps(Mat& img, const vector<Lamp>& lamps) {
    for (const auto& lamp : lamps) {
        Point2f vertices[4];
        lamp.rect.points(vertices);
        for (int i = 0; i < 4; i++) {
            line(img, vertices[i], vertices[(i + 1) % 4], Scalar(255, 0, 0), 2);
        }
        circle(img, lamp.center, 3, Scalar(0, 0, 255), -1);
    }
}

void ArmorDetector::drawArmors(Mat& img, const vector<vector<Point2f>>& armors) {
    for (const auto& armor : armors) {
        // 绘制装甲板边界
        for (size_t i = 0; i < 4; i++) {
            line(img, armor[i], armor[(i + 1) % 4], Scalar(0, 255, 0), 3);
        }
        
        // 绘制角点
        for (size_t i = 0; i < 4; i++) {
            circle(img, armor[i], 5, Scalar(0, 165, 255), -1);
        }
        
        // 绘制中心点
        Point2f center(0, 0);
        for (const auto& pt : armor) center += pt;
        center *= 0.25f;
        circle(img, center, 6, Scalar(255, 0, 0), -1);
    }
}