#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    string path = "D:\\Cpp_projects\\Hole_Detection\\Hole Detection\\2182.png";
    Mat src = imread(path);
    if (src.empty()) { cout << "Read failed\n"; return -1; }

    Mat gray, bin, eroded, result;
    cvtColor(src, gray, COLOR_BGR2GRAY);
    medianBlur(gray, gray, 5);
    GaussianBlur(gray, gray, Size(3, 3), 0);
    threshold(gray, bin, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);
    morphologyEx(bin, bin, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(5, 5)));
    erode(bin, eroded, getStructuringElement(MORPH_ELLIPSE, Size(3, 3)));

    vector<vector<Point>> contours;
    findContours(eroded, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    cout << "Contours: " << contours.size() << endl;

    result = src.clone();
    double imgArea = (double)src.total();
    int count = 0;

    for (auto& c : contours) {
        double area = contourArea(c);
        if (area < imgArea * 1e-5) continue;

        RotatedRect r = minAreaRect(c);
        float w = r.size.width, h = r.size.height;
        if (w < 2 || h < 2) continue;

        float aspect = min(w, h) / max(w, h);
        double fill = area / ((double)w * h);
        cout << "area=" << (int)area << " w=" << (int)w << " h=" << (int)h
            << " aspect=" << aspect << " fill=" << fill << endl;

        if (aspect > 0.85 && fill > 0.6 && fill < 0.9) {
            ++count;
            int rad = (int)((w + h) / 4);
            circle(result, r.center, rad, Scalar(0, 255, 0), 2);
            circle(result, r.center, 3, Scalar(0, 0, 255), -1);
            putText(result, to_string(count),
                Point((int)r.center.x - 10, (int)r.center.y - rad - 5),
                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);
        }
    }

    cout << "Holes: " << count << endl;
    // 显示图像
    imshow("1_Gray", gray);
    imshow("2_Binary", bin);
    imshow("3_Eroded", eroded);
    imshow("4_Result", result);

    // 自动保存图像（保存到当前工程目录下）
    imwrite("1_Gray.jpg", gray);
    imwrite("2_Binary.jpg", bin);
    imwrite("3_Eroded.jpg", eroded);
    imwrite("4_Result.jpg", result);

    // 等待按键
    waitKey(0);
    return 0;
}
