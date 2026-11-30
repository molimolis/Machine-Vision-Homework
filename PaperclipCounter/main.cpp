#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>

using namespace cv;
using namespace std;

int main() {
    // 保持你原来的绝对路径不变
    string imagePath = "D:\\Cpp_projects\\PaperclipCounter\\PaperclipCounter\\2181.png";
    Mat srcImage = imread(imagePath);
    if (srcImage.empty()) {
        cout << "Error: Cannot read the image. Check the file path!" << endl;
        return -1;
    }

    // 1. 转换为灰度图
    Mat grayImage;
    cvtColor(srcImage, grayImage, COLOR_BGR2GRAY);

    // 2. 高斯模糊去噪
    Mat blurredImage;
    GaussianBlur(grayImage, blurredImage, Size(5, 5), 0);

    // 3. 二值化处理 (反转：让回形针变白，背景变黑)
    Mat binaryImage;
    threshold(blurredImage, binaryImage, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);

    // 4. 形态学开运算：专门用来消除最边缘的细小杂线（防止边缘大框）
    Mat kernel = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(binaryImage, binaryImage, MORPH_OPEN, kernel);

    // 5. 寻找轮廓
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binaryImage, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    int clipCount = 0; // 记录找到的有效回形针数量
    Mat resultImage = srcImage.clone(); // 准备结果图

    // 6. 遍历轮廓，筛选、去边、画框标号
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);

        // 面积过滤：太小的噪点不要，太大的长条(比如边框)不要
        if (area > 300 && area < 15000) {

            Rect boundingRect = cv::boundingRect(contours[i]);

            // 核心修复：过滤掉贴在图片边缘的轮廓
            if (boundingRect.x < 5 ||
                boundingRect.y < 5 ||
                boundingRect.x + boundingRect.width > srcImage.cols - 5 ||
                boundingRect.y + boundingRect.height > srcImage.rows - 5) {
                continue;
            }

            clipCount++; // 确保框不在边缘，才算一个真实的回形针

            // 画绿色矩形框
            rectangle(resultImage, boundingRect, Scalar(0, 255, 0), 2);

            // 标序号
            string label = to_string(clipCount);
            Point textOrg(boundingRect.x + 5, boundingRect.y + 20);
            putText(resultImage, label, textOrg, FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 0, 255), 2);
        }
    }

    // 7. 在图片最上方显示总数
    string countText = "Total: " + to_string(clipCount);
    putText(resultImage, countText, Point(30, 40), FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 255, 255), 2);

    // ==========================================
    // 8. 自动保存图片
    // ==========================================
    // 只要你跑一次程序，就会在工程目录（或x64/Debug）下生成这两张图
    imwrite("Result_Clips.jpg", resultImage);
    imwrite("Binary_Image.jpg", binaryImage);
    cout << "Images saved successfully!" << endl;

    // 9. 显示结果
    imshow("Result - Clips Counted", resultImage);
    // imshow("Binary Image", binaryImage); // 想看黑白图可以取消注释

    cout << "Paperclip Count: " << clipCount << endl;

    waitKey(0);
    destroyAllWindows();

    return 0;
}