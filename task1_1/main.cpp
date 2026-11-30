#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    string imagePath = "C:\\Users\\24261\\Desktop\\8818.png";
    Mat img = imread(imagePath, IMREAD_COLOR);
    if (img.empty()) {
        cout << "读图失败，请检查路径!" << endl;
        return -1;
    }

    // 1. 缩放图片
    double scale = min(800.0 / img.cols, 800.0 / img.rows);
    if (scale > 1.0) scale = 1.0;
    Mat img_small;
    resize(img, img_small, Size(), scale, scale);

    // 2. 灰度化与二值化
    Mat gray, binary;
    cvtColor(img_small, gray, COLOR_BGR2GRAY);
    medianBlur(gray, gray, 9);
    threshold(gray, binary, 0, 255, THRESH_BINARY | THRESH_OTSU);

    // 3. 找最大轮廓
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    if (contours.empty()) return -1;

    int maxIdx = 0;
    for (size_t i = 1; i < contours.size(); i++) {
        if (contourArea(contours[i]) > contourArea(contours[maxIdx])) maxIdx = (int)i;
    }

    // 4. 最小外接矩形
    RotatedRect minRect = minAreaRect(contours[maxIdx]);
    Point2f pts[4];
    minRect.points(pts);

    // ★ 修复：必须用距离来判断长边，不能用 minRect.size 的大小！
    double d01 = norm(pts[0] - pts[1]);
    double d12 = norm(pts[1] - pts[2]);

    Point2f p1, p2, p3, p4;
    if (d01 > d12) {
        p1 = pts[0]; p2 = pts[1]; // 长边
        p3 = pts[2]; p4 = pts[3]; // 平行的另一条长边
    }
    else {
        p1 = pts[1]; p2 = pts[2];
        p3 = pts[3]; p4 = pts[0];
    }

    // 5. 计算倾角与宽度
    double angle = atan2(p2.y - p1.y, p2.x - p1.x) * 180.0 / CV_PI;
    if (angle < 0) angle += 180.0;
    double tiltAngle = (angle > 90.0) ? (180.0 - angle) : angle;

    // 宽度取较短边的像素距离（同样用 norm 避免 size 属性的坑）
    double widthPx = min(d01, d12) / scale;

    // 6. 画图（使用向量放大法画无限线，避免斜率计算崩溃）
    Mat result = img_small.clone();

    Point2f vec1 = (p2 - p1) * 1000;
    line(result, p1 - vec1, p1 + vec1, Scalar(0, 255, 255), 2);

    Point2f vec2 = (p4 - p3) * 1000;
    line(result, p3 - vec2, p3 + vec2, Scalar(0, 255, 255), 2);

    // 7. 文字输出
    char buf1[64], buf2[64];
    sprintf_s(buf1, "Tilt Angle: %.2f deg", tiltAngle);
    sprintf_s(buf2, "Width: %.2f px", widthPx);
    putText(result, buf1, Point(20, 40), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 255), 2);
    putText(result, buf2, Point(20, 70), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 255), 2);

    cout << "Tilt Angle: " << tiltAngle << " deg" << endl;
    cout << "Width (px): " << widthPx << " px" << endl;

    imshow("Binary", binary);
    imshow("Result", result);
    waitKey(0);
    return 0;
}
