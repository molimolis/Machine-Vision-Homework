#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    Mat src = imread("C:\\Users\\24261\\Desktop\\2183.png");
    if (src.empty()) {
        cout << "Error: Image not found!" << endl;
        return -1;
    }

    // 1. 预处理：灰度化 + 中值滤波降噪
    Mat gray, blurred;
    cvtColor(src, gray, COLOR_BGR2GRAY);
    medianBlur(gray, blurred, 5);

    // 2. 边缘检测 (展示霍夫的底层依据)
    Mat edges;
    Canny(blurred, edges, 100, 200);
    Mat edges_bgr;
    cvtColor(edges, edges_bgr, COLOR_GRAY2BGR); // 转彩色方便拼图

    // 3. 霍夫圆变换
    vector<Vec3f> circles;
    int minRadius = max(15, (int)(src.cols * 0.025));
    int maxRadius = (int)(src.cols * 0.15);

    HoughCircles(blurred, circles, HOUGH_GRADIENT,
        1, minRadius * 2, 100, 30, minRadius, maxRadius);

    // 4. 绘制结果
    Mat result = src.clone();
    int count = 0;

    for (size_t i = 0; i < circles.size(); i++) {
        count++;
        Point center(cvRound(circles[i][0]), cvRound(circles[i][1]));
        int radius = cvRound(circles[i][2]);

        circle(result, center, 3, Scalar(0, 0, 255), -1);
        circle(result, center, radius, Scalar(0, 255, 0), 2);
        putText(result, to_string(count), Point(center.x - 10, center.y + 10),
            FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 0, 0), 2);
    }

    // 在结果图左下角加上英文总数
    string total_text = "Total Coins: " + to_string(count);
    putText(result, total_text, Point(30, src.rows - 30),
        FONT_HERSHEY_SIMPLEX, 1.2, Scalar(0, 255, 255), 3);

    // ================= 5. 制作“三图横向拼图” =================
    putText(src, "1. Original", Point(20, 40), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 255), 2);
    putText(edges_bgr, "2. Canny Edges", Point(20, 40), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 255), 2);
    putText(result, "3. Detection Result", Point(20, 40), FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 255), 2);

    Mat final_all;
    hconcat(src, edges_bgr, final_all);
    hconcat(final_all, result, final_all); // 三图合一

    // ================= 6. 自适应缩放显示 =================
    Mat display_img;
    // 假设屏幕最大宽度支持 1500 像素，超过就自动等比缩小
    int max_display_width = 1500;
    if (final_all.cols > max_display_width) {
        double scale = (double)max_display_width / final_all.cols;
        resize(final_all, display_img, Size(), scale, scale);
    }
    else {
        display_img = final_all;
    }

    // 显示（绝对不会超出屏幕）
    imshow("Processing Pipeline", display_img);

    // 保存原画质大图，用于 Github 展示
    imwrite("result_pipeline.jpg", final_all);

    cout << "Total coins detected: " << count << endl;
    waitKey(0);

    return 0;
}