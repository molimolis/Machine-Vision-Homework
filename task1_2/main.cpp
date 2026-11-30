#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;

struct RectInfo {
    Rect rect;
    double area;
};

bool compareArea(const RectInfo& a, const RectInfo& b) {
    return a.area > b.area;
}

int main()
{
    // 1. 读取图像（你的原路径）
    Mat src = imread("C:\\Users\\24261\\Desktop\\8818.png");
    if (src.empty()) return -1;

    // 2. 精准转正
    Mat gray_init, binary_init;
    cvtColor(src, gray_init, COLOR_BGR2GRAY);
    threshold(gray_init, binary_init, 0, 255, THRESH_BINARY | THRESH_OTSU);

    vector<vector<Point>> init_contours;
    findContours(binary_init, init_contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    vector<Point> maxCnt;
    double maxArea = 0;
    for (size_t i = 0; i < init_contours.size(); i++) {
        if (contourArea(init_contours[i]) > maxArea) { maxArea = contourArea(init_contours[i]); maxCnt = init_contours[i]; }
    }

    RotatedRect maxRect = minAreaRect(maxCnt);
    Point2f pts[4];
    maxRect.points(pts);
    double len1 = norm(pts[0] - pts[1]);
    double len2 = norm(pts[1] - pts[2]);
    Point2f p1, p2;
    if (len1 > len2) { p1 = pts[0]; p2 = pts[1]; }
    else { p1 = pts[1]; p2 = pts[2]; }

    double angleDeg = atan2(p2.y - p1.y, p2.x - p1.x) * 180.0 / CV_PI;
    Point2f center((float)(src.cols / 2.0), (float)(src.rows / 2.0));
    Mat rotMat = getRotationMatrix2D(center, angleDeg, 1.0);
    Mat rotated_src;
    warpAffine(src, rotated_src, rotMat, src.size(), INTER_CUBIC, BORDER_CONSTANT, Scalar(0, 0, 0));

    // 3. 平滑二值化
    Mat gray, blurred, binary;
    cvtColor(rotated_src, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, blurred, Size(9, 9), 0);
    threshold(blurred, binary, 0, 255, THRESH_BINARY | THRESH_OTSU);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(binary, binary, MORPH_OPEN, kernel);
    morphologyEx(binary, binary, MORPH_CLOSE, kernel);

    // 4. 获取并排序矩形
    Mat result = rotated_src.clone();
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_CCOMP, CHAIN_APPROX_SIMPLE);

    vector<RectInfo> validRects;
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        if (area > 1000) {
            Rect rect = boundingRect(contours[i]);
            validRects.push_back({ rect, area });
        }
    }

    sort(validRects.begin(), validRects.end(), compareArea);

    // 5. 画线
    if (validRects.size() >= 1) {
        Rect outer = validRects[0].rect;
        line(result, Point(outer.x, outer.y), Point(outer.x + outer.width, outer.y), Scalar(0, 255, 255), 2, LINE_AA);
        line(result, Point(outer.x, outer.y + outer.height), Point(outer.x + outer.width, outer.y + outer.height), Scalar(0, 255, 255), 2, LINE_AA);
        line(result, Point(outer.x + outer.width, outer.y), Point(outer.x + outer.width, outer.y + outer.height), Scalar(0, 0, 255), 2, LINE_AA);
    }

    if (validRects.size() >= 2) {
        Rect inner = validRects[1].rect;
        line(result, Point(inner.x, inner.y), Point(inner.x + inner.width, inner.y), Scalar(0, 255, 255), 2, LINE_AA);
        line(result, Point(inner.x, inner.y + inner.height), Point(inner.x + inner.width, inner.y + inner.height), Scalar(0, 255, 255), 2, LINE_AA);
    }

    // ==========================================
    // 【修改点】：保存到工程目录（相对路径）
    // ==========================================
    imwrite("result_5lines.jpg", result);
    imwrite("binary_smooth.jpg", binary);

    // 6. 显示
    auto show_resized = [](const string& winName, const Mat& img) {
        int max_w = 1000;
        Mat show_img;
        if (img.cols > max_w) {
            double scale = (double)max_w / img.cols;
            resize(img, show_img, Size(), scale, scale);
        }
        else {
            show_img = img;
        }
        imshow(winName, show_img);
        };

    show_resized("Smooth Binary", binary);
    show_resized("Perfect Lines", result);

    waitKey(0);
    return 0;
}