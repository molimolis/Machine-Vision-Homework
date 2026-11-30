#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>

using namespace cv;
using namespace std;

int main() {
    // 1. 读取图像（改成你自己的绝对路径）
    Mat src = imread("C:\\Users\\24261\\Desktop\\book.jpg");
    if (src.empty()) return -1;

    // 2. 老师说的：三通道差值分离背景
    vector<Mat> channels;
    split(src, channels);
    Mat diff;
    // 背景是木纹（偏黄，R大），书是蓝色（B大），直接求差值
    absdiff(channels[0], channels[2], diff);

    Mat binary;
    threshold(diff, binary, 40, 255, THRESH_BINARY);

    // 用大一点的核做闭运算，把书的白色书脊也包进去，边缘更平滑
    Mat kernel = getStructuringElement(MORPH_RECT, Size(9, 9));
    morphologyEx(binary, binary, MORPH_CLOSE, kernel);

    // 3. 找最大轮廓（书本）
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    RotatedRect maxRect;
    double maxArea = 0;
    for (size_t i = 0; i < contours.size(); i++) {
        if (contourArea(contours[i]) > maxArea) {
            maxArea = contourArea(contours[i]);
            maxRect = minAreaRect(contours[i]);
        }
    }

    // 4. 拿书本的“短边”去和水平线比，算角度
    Point2f pts[4];
    maxRect.points(pts); // 获取外接矩形的 4 个角点

    // 算四条边的长度，找出短边
    double len1 = norm(pts[0] - pts[1]);
    double len2 = norm(pts[1] - pts[2]);

    Point2f p1, p2;
    // 找出哪条是短边
    if (len1 < len2) {
        p1 = pts[0]; p2 = pts[1];
    }
    else {
        p1 = pts[1]; p2 = pts[2];
    }

    // 计算短边向量与水平线的夹角（弧度转角度）
    double angle = atan2(p2.y - p1.y, p2.x - p1.x) * 180.0 / CV_PI;

    // 把角度限制在 ±90 度以内，防止乱翻转
    if (angle > 90) angle -= 180;
    if (angle < -90) angle += 180;

    // 5. 整张图片一起转（反向修正角度）
    Point2f center(maxRect.center.x, maxRect.center.y);

    // 注意：传入 angle，因为 getRotationMatrix2D 里的正角度是逆时针。
    // 如果短边向下倾斜（顺时针歪了，angle 是正的），就需要逆时针转回来。
    Mat rotMat = getRotationMatrix2D(center, angle, 1.0);

    // 计算旋转后的大画布尺寸（防止图片四个角被切掉）
    double radians = angle * CV_PI / 180.0;
    int new_w = (int)(src.cols * abs(cos(radians)) + src.rows * abs(sin(radians)));
    int new_h = (int)(src.cols * abs(sin(radians)) + src.rows * abs(cos(radians)));

    // 平移中心，保证旋转后还在画布正中间
    rotMat.at<double>(0, 2) += (new_w - src.cols) / 2.0;
    rotMat.at<double>(1, 2) += (new_h - src.rows) / 2.0;

    // 执行整图旋转，空余部分填纯白
    Mat result;
    warpAffine(src, result, rotMat, Size(new_w, new_h), INTER_CUBIC, BORDER_CONSTANT, Scalar(255, 255, 255));

    // ==========================================
    // 保存图片到工程目录（相对路径）
    // ==========================================
    imwrite("Original.jpg", src);        // 保存原图
    imwrite("Corrected.jpg", result);    // 保存转正后的结果图
    cout << "Images saved successfully!" << endl;

    // 6. 解决“弹出来占满屏幕”的问题
    Mat showSrc, showResult;
    int maxW = 800; // 限制最大宽度为 800 像素
    double scale = (result.cols > maxW) ? (double)maxW / result.cols : 1.0;

    if (scale < 1.0) {
        resize(src, showSrc, Size(), scale * (double)src.cols / result.cols, scale * (double)src.rows / result.rows);
        resize(result, showResult, Size(), scale, scale);
    }
    else {
        showSrc = src;
        showResult = result;
    }

    // 7. 显示
    imshow("Original", showSrc);
    imshow("Corrected", showResult);
    waitKey(0);

    return 0;
}