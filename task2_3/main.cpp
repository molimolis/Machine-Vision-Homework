#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <vector>

using namespace cv;
using namespace std;

// 封装一个查表法提亮 Y 通道的函数
Mat gammaCorrectYChannel(const Mat& src, float gamma) {
    Mat ycrcb;
    cvtColor(src, ycrcb, COLOR_BGR2YCrCb);
    vector<Mat> channels;
    split(ycrcb, channels);

    // 对 Y 通道（亮度）建立 LUT
    uchar lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = saturate_cast<uchar>(pow(i / 255.0f, gamma) * 255.0f);
    }

    // 查表替换 Y 通道像素
    for (int i = 0; i < channels[0].rows; i++) {
        for (int j = 0; j < channels[0].cols; j++) {
            channels[0].at<uchar>(i, j) = lut[channels[0].at<uchar>(i, j)];
        }
    }

    merge(channels, ycrcb);
    Mat dst;
    cvtColor(ycrcb, dst, COLOR_YCrCb2BGR);
    return dst;
}

int main() {
    // 读取图片：现在它会去 main.cpp 所在的目录下找 146.png
    Mat src = imread("146.png", IMREAD_COLOR);
    if (src.empty()) {
        cout << "Error: Cannot load 146.png! Make sure it is in the project folder." << endl;
        system("pause");
        return -1;
    }

    // 缩小窗口，方便观看
    if (src.cols > 1000) resize(src, src, Size(800, src.rows * 800 / src.cols));

    // Gamma 参数设置
    Mat dst1 = gammaCorrectYChannel(src, 0.2f);
    Mat dst2 = gammaCorrectYChannel(src, 0.3f);

    imshow("Original", src);
    imshow("Gamma 0.2", dst1);
    imshow("Gamma 0.3 (Hidden Text)", dst2);

    // 直接写文件名，保存在当前项目目录下
    imwrite("result_gamma_02.jpg", dst1);
    imwrite("result_gamma_03.jpg", dst2);

    cout << "Images saved successfully in the project folder." << endl;

    waitKey(0);
    return 0;
}