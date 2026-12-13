#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <chrono>

using namespace cv;
using namespace std;
using namespace std::chrono;

int main() {
    string imagePath = "face.png"; // 替换为你的图片路径
    Mat src = imread(imagePath, IMREAD_GRAYSCALE);

    if (src.empty()) {
        cout << "Error: Image not found!" << endl;
        return -1;
    }

    float gamma = 1.0f / 2.2f;

    Mat dst_method1 = src.clone();
    auto start1 = high_resolution_clock::now();

    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            float norm_val = src.at<uchar>(i, j) / 255.0f;
            float out_val = pow(norm_val, gamma);
            dst_method1.at<uchar>(i, j) = saturate_cast<uchar>(out_val * 255.0f);
        }
    }

    auto end1 = high_resolution_clock::now();
    auto duration1 = duration_cast<microseconds>(end1 - start1).count();
    cout << "Method 1 Time: " << duration1 << " us" << endl;

    Mat dst_method2 = src.clone();
    uchar lut[256];

    for (int i = 0; i < 256; i++) {
        float norm_val = i / 255.0f;
        float out_val = pow(norm_val, gamma);
        lut[i] = saturate_cast<uchar>(out_val * 255.0f);
    }

    auto start2 = high_resolution_clock::now();

    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            dst_method2.at<uchar>(i, j) = lut[src.at<uchar>(i, j)];
        }
    }

    auto end2 = high_resolution_clock::now();
    auto duration2 = duration_cast<microseconds>(end2 - start2).count();
    cout << "Method 2 Time: " << duration2 << " us" << endl;
    cout << "Speedup: " << (float)duration1 / duration2 << " x" << endl;

    imshow("Original", src);
    imshow("Gamma Corrected", dst_method2);

    imwrite("result_gamma.jpg", dst_method2);

    waitKey(0);
    return 0;
}