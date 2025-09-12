#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

// 三通道双线性插值函数
Vec3b bilinearInterpolation(const Mat& src, float x, float y) {
    int x1 = static_cast<int>(x);
    int y1 = static_cast<int>(y);
    int x2 = min(x1 + 1, src.cols - 1);
    int y2 = min(y1 + 1, src.rows - 1);

    float dx = x - x1;
    float dy = y - y1;

    Vec3b q11 = src.at<Vec3b>(y1, x1);
    Vec3b q21 = src.at<Vec3b>(y1, x2);
    Vec3b q12 = src.at<Vec3b>(y2, x1);
    Vec3b q22 = src.at<Vec3b>(y2, x2);

    Vec3b result;
    for (int i = 0; i < 3; ++i) {
        float interpolated = 
            q11[i] * (1 - dx) * (1 - dy) +
            q21[i] * dx * (1 - dy) +
            q12[i] * (1 - dx) * dy +
            q22[i] * dx * dy;
        result[i] = saturate_cast<uchar>(interpolated);
    }
    return result;
}

// 图像放大函数
Mat resizeImage(const Mat& src, float scale) {
    int dstWidth = static_cast<int>(src.cols * scale);
    int dstHeight = static_cast<int>(src.rows * scale);

    // 处理目标尺寸为0的情况（当scale过小时）
    dstWidth = max(dstWidth, 1);
    dstHeight = max(dstHeight, 1);

    Mat dst(dstHeight, dstWidth, src.type());

    for (int y = 0; y < dstHeight; y++) {
        for (int x = 0; x < dstWidth; x++) {
            // 计算几何对齐的坐标
            float srcX = (dstWidth > 1) ? (static_cast<float>(x) * (src.cols - 1) / (dstWidth - 1)) : 0.5f;
            float srcY = (dstHeight > 1) ? (static_cast<float>(y) * (src.rows - 1) / (dstHeight - 1)) : 0.5f;

            dst.at<Vec3b>(y, x) = bilinearInterpolation(src, srcX, srcY);
        }
    }

    return dst;
}

int main(int argc, char* argv[]) {
    char* filename = (char*)"D:\\Practice\\homework\\bilinearinterpolation\\图例.jpg";    
    if (argc == 2) {
        filename = argv[1];
    }

    cout << filename << endl;
    // 读取彩色图像
    Mat src = imread(filename, IMREAD_COLOR);
    if (src.empty()) {
        cout << "无法加载图像！" << endl;
        return -1;
    }

    float scale = 1.5f; // 放大倍数

    Mat dst = resizeImage(src, scale);

    imwrite("output.jpg", dst);

    imshow("原图", src);
    imshow("放大后的图像", dst);
    waitKey(0);

    return 0;
}