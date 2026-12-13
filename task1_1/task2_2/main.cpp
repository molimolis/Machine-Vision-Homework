#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    // 1. 读取彩色图像
    Mat src = imread("D:\\Cpp_projects\\task2_2\\color.jpg", IMREAD_COLOR);
    if (src.empty()) {
        cout << "Error: Cannot load D:\\color.jpg" << endl;
        return -1;
    }

    // 解决窗口太大的问题：等比例缩小
    if (src.cols > 1000) {
        resize(src, src, Size(800, src.rows * 800 / src.cols));
    }

    // 2. 拆分 B, G, R 通道
    vector<Mat> channels;
    split(src, channels);

    // 3. 分别对三个通道调用 equalizeHist
    equalizeHist(channels[0], channels[0]); // B 通道
    equalizeHist(channels[1], channels[1]); // G 通道
    equalizeHist(channels[2], channels[2]); // R 通道

    // 4. 合并通道
    Mat dst;
    merge(channels, dst);

    // 显示结果
    imshow("Original", src);
    imshow("3-Channel Equalize", dst);

    // ==========================================
    // 关键：把处理后的图片保存到本地
    // ==========================================
    imwrite("D:\\result_task2.jpg", dst);
    cout << "Image saved successfully to D:\\result_task2.jpg" << endl;

    waitKey(0);
    return 0;
}