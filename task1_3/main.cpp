#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    // 1. Read image (Make sure the path is correct)
    Mat src = imread("C:\\Users\\24261\\Desktop\\3914.png");
    if (src.empty()) {
        cout << "Error: Image load failed! Check the path." << endl;
        return -1;
    }

    // 2. Separate color channels to detect the colored photo region
    vector<Mat> channels;
    split(src, channels);
    Mat diff;
    absdiff(channels[2], channels[0], diff); // Difference between R and B channels

    // 3. Thresholding to create a binary mask
    Mat binary;
    threshold(diff, binary, 30, 255, THRESH_BINARY);

    // 4. Find the largest contour and its bounding rotated rectangle
    vector<vector<Point>> contours;
    findContours(binary, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    RotatedRect maxRect;
    double maxArea = 0;
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        if (area > maxArea) {
            maxArea = area;
            maxRect = minAreaRect(contours[i]);
        }
    }

    // 5. Calculate the rotation angle
    float angle = maxRect.angle;
    Size rect_size = maxRect.size;
    if (angle < -45.0) {
        angle += 90.0;
        swap(rect_size.width, rect_size.height);
    }

    // 6. Rotate and crop the photo in one step
    Mat rotMat = getRotationMatrix2D(maxRect.center, angle, 1.0);

    // Adjust translation to center the cropped image
    rotMat.at<double>(0, 2) += rect_size.width / 2.0 - maxRect.center.x;
    rotMat.at<double>(1, 2) += rect_size.height / 2.0 - maxRect.center.y;

    Mat croppedPhoto;
    // Output directly to the cropped size to avoid black borders
    warpAffine(src, croppedPhoto, rotMat, rect_size, INTER_CUBIC);

    // 7. Create a pure white background and paste the corrected photo
    Mat result(src.size(), src.type(), Scalar(255, 255, 255));

    int offsetX = (src.cols - croppedPhoto.cols) / 2;
    int offsetY = (src.rows - croppedPhoto.rows) / 2;

    croppedPhoto.copyTo(result(Rect(offsetX, offsetY, croppedPhoto.cols, croppedPhoto.rows)));

    // 8. Display results
    imshow("Original", src);
    imshow("Corrected & White Background", result);
    waitKey(0);

    return 0;
}