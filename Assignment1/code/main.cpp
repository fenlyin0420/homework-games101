#include "Triangle.hpp"
#include "rasterizer.hpp"
#include <eigen3/Eigen/Eigen>
#include <iostream>
#include <opencv2/opencv.hpp>

constexpr double MY_PI = 3.1415926;

/**
 * 视图变换矩阵
 */
Eigen::Matrix4f get_view_matrix(Eigen::Vector3f eye_pos, float rotation_angle)
{
    Eigen::Matrix4f view = Eigen::Matrix4f::Identity();

    Eigen::Matrix4f rotation_y;
    float a = rotation_angle  * MY_PI / 180;
    rotation_y << cos(a), 0, -sin(a), 0,
                  0, 1, 0, 0,
                  sin(a), 0, cos(a), 0,
                  0, 0, 0, 1;


    Eigen::Matrix4f translate;
    translate << 1, 0, 0, -eye_pos[0], 
                 0, 1, 0, -eye_pos[1], 
                 0, 0, 1, -eye_pos[2], 
                 0, 0, 0, 1;

    view = rotation_y * translate * view;

    return view;
}

/**
 * 模型变换矩阵
 * @param rotation_angle 模型在局部坐标系下绕 z 轴的旋转角度， 单位为角度制
 */
Eigen::Matrix4f get_model_matrix(float rotation_angle)
{
    Eigen::Matrix4f model = Eigen::Matrix4f::Identity();

    // TODO: Implement this function
    // Create the model matrix for rotating the triangle around the Z axis.
    // Then return it.
    // Pi / 180 = h / j
    // h = Pi * j / 180
    // j = h * 180 / Pi
    // cmath 中的三角函数接收弧度制的角度
    float a = rotation_angle  * MY_PI / 180;
    model << cos(a), -sin(a), 0, 0,
             sin(a), cos(a), 0, 0,
             0, 0, 1, 0,
             0, 0, 0, 1;
    return model;
}

/**
 * 投影变换矩阵
 * 将定义在摄像机坐标系中的立方体变换到 [-1, 1]^3
 * @param eye_fov 垂直视野，角度制
 * @param aspect_ratio 长宽比
 */
Eigen::Matrix4f get_projection_matrix(float eye_fov, float aspect_ratio,
                                      float zNear, float zFar)
{
    // Students will implement this function

    Eigen::Matrix4f projection = Eigen::Matrix4f::Identity();

    // TODO: Implement this function
    // Create the projection matrix for the given parameters.
    // Then return it.
    float alpha = eye_fov * MY_PI / 180;
    float n = -zNear, f = -zFar;
    float t = tan(alpha/2) * zNear, r = t * aspect_ratio;
    float b = -t, l = -r;


    Eigen::Matrix4f p2o;
    p2o << n, 0, 0, 0,
           0, n, 0, 0,
           0, 0, n+f, -n*f,
           0, 0, 1, 0;

    // 平移到原点的矩阵
    Eigen::Matrix4f translation; 
    translation << 1, 0, 0, -(l+r)/2,
                   0, 1, 0, -(b+t)/2,
                   0, 0, 1, -(n+f)/2,
                   0, 0, 0, 1;
    // 伸缩矩阵
    Eigen::Matrix4f zoom;
    zoom << 2/(r-l), 0, 0, 0,
            0, 2/(t-b), 0, 0,
            0, 0, 2/(n-f), 0,
            0, 0, 0, 1;

    Eigen::Matrix4f o = zoom * translation;
    
    projection = o * p2o;
    return projection;
}

Eigen::Matrix4f get_viewport_matrix(int nx, int ny)
{
    Eigen::Matrix4f vp;
    vp << nx/2, 0, 0, (nx-1)/2,
          0, ny/2, 0, (ny-1)/2,
          0, 0, 1, 0,
          0, 0, 0, 1;
    return vp;
}

int main(int argc, const char** argv)
{
    float angle = 0;
    bool command_line = false;
    std::string filename = "output.png";

    if (argc >= 3) {
        command_line = true;
        angle = std::stof(argv[2]); // -r by default
        if (argc == 4) {
            filename = std::string(argv[3]);
        }
        else
            return 0;
    }

    int w = 700, h = 700;
    rst::rasterizer r(w, h);

    // 摄像机位置
    Eigen::Vector3f eye_pos = {0, 0, 10};

    std::vector<Eigen::Vector3f> pos{{2, 0, 0}, {0, 2, 0}, {-2, 0, 0},
                                     {2, 0, -5}, {0, 2, -5}, {-2, 0, -5}}; // 直接给出了模型在世界坐标系下的顶点坐标

    std::vector<Eigen::Vector3i> ind{{0, 1, 2}, {3, 4, 5}};

    auto pos_id = r.load_positions(pos);
    auto ind_id = r.load_indices(ind);

    int key = 0;
    int frame_count = 0;

    if (command_line) {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_model_matrix(angle));
        r.set_view(get_view_matrix(eye_pos, angle));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        r.draw(pos_id, ind_id, rst::Primitive::Triangle);
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data()); 
        image.convertTo(image, CV_8UC3, 1.0f);

        cv::imwrite(filename, image);

        return 0;
    }
    r.flag = 1;
    while (key != 27) {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_model_matrix(angle));
        r.set_view(get_view_matrix(eye_pos, angle));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));
        r.set_viewport(get_viewport_matrix(w, h));

        r.draw(pos_id, ind_id, rst::Primitive::Triangle);

        cv::Mat image(w, h, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);
        cv::imshow("image", image);
        key = cv::waitKey(10);

        std::cout << "frame count: " << frame_count++ << '\n';

        if (key == 'a') {
            angle += 10;
        }
        else if (key == 'd') {
            angle -= 10;
        }
    }

    return 0;
}
