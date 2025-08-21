#include "tools/visualiser.h"

#ifdef USE_OPENCV
#include <opencv2/opencv.hpp>
#endif

void Visualizer::show(
    const Data& data,
    const Eigen::VectorXd& params,
    const std::string& shape,
    const std::string& windowName)
{
#ifndef USE_OPENCV
    (void)data; (void)params; (void)shape; (void)windowName;
    std::cerr << "OpenCV not enabled. Compile with -DUSE_OPENCV to visualize." << std::endl;
    return;
#else
    const int WIDTH  = 1920;
    const int HEIGHT = 1080;

    cv::Mat img(HEIGHT, WIDTH, CV_8UC3, cv::Scalar(255, 255, 255));

    // ---- Compute bounding box of data to normalize ----
    auto& X = data.getX();
    auto& Y = data.getY();
    double minX = *std::min_element(X.begin(), X.end());
    double maxX = *std::max_element(X.begin(), X.end());
    double minY = *std::min_element(Y.begin(), Y.end());
    double maxY = *std::max_element(Y.begin(), Y.end());

    double rangeX = maxX - minX;
    double rangeY = maxY - minY;
    double scale  = 0.8 * std::min(WIDTH / rangeX, HEIGHT / rangeY);  // leave margin
    double offsetX = (WIDTH  - scale * (minX + maxX)) / 2.0;
    double offsetY = (HEIGHT - scale * (minY + maxY)) / 2.0;

    auto toCanvas = [&](double x, double y) {
        int cx = static_cast<int>(scale * x + offsetX);
        int cy = static_cast<int>(scale * y + offsetY);
        return cv::Point(cx, cy);
    };

    // ---- Draw noisy data points ----
    for (size_t i = 0; i < data.getSize(); ++i) {
        cv::circle(img, toCanvas(X[i], Y[i]), 2, cv::Scalar(0, 0, 255), -1);
    }

    // ---- Draw fitted shape ----
    if (shape == "circle") {
        cv::Point c = toCanvas(params[0], params[1]);
        int r = static_cast<int>(scale * params[2]);
        cv::circle(img, c, r, cv::Scalar(0, 255, 0), 2);
    }
    else if (shape == "ellipse") {
        cv::Point c = toCanvas(params[0], params[1]);
        cv::Size axes(static_cast<int>(scale * params[2]),
                      static_cast<int>(scale * params[3]));
        cv::ellipse(img, c, axes, params[4] * 180.0 / M_PI,
                    0, 360, cv::Scalar(0, 255, 0), 2);
    }
else if (shape == "rectangle" || shape == "square") {
    // params: [cx, cy, w, h, (optional) theta]
    double cx = params[0];
    double cy = params[1];
    double w  = params[2]; // full width in data units
    double h  = params[3]; // full height in data units
    double theta = 0.0;
    if (params.size() >= 5) theta = params[4]; // radians

    // Convert center to pixel coordinates (use the same scale/offset used by toCanvas)
    double centerPxX = scale * cx + offsetX;
    double centerPxY = scale * cy + offsetY;

    // Convert sizes to pixels
    float widthPx  = static_cast<float>(std::abs(scale * w));
    float heightPx = static_cast<float>(std::abs(scale * h));

    // OpenCV expects angle in degrees (and uses clockwise convention for the rect)
    float angleDeg = static_cast<float>(theta * 180.0 / M_PI);

    // Construct RotatedRect using pixel center & pixel sizes
    cv::RotatedRect rRect(
        cv::Point2f(static_cast<float>(centerPxX), static_cast<float>(centerPxY)),
        cv::Size2f(widthPx, heightPx),
        angleDeg
    );

    // Get corner points and draw lines
    cv::Point2f v[4];
    rRect.points(v);
    for (int k = 0; k < 4; ++k) {
        // convert to integer points for drawing
        cv::Point p1 = cv::Point(cv::Point2f(v[k]));
        cv::Point p2 = cv::Point(cv::Point2f(v[(k+1)%4]));
        cv::line(img, p1, p2, cv::Scalar(0, 255, 0), 2);
    }
}


    // ---- Show window ----
    cv::namedWindow(windowName, cv::WINDOW_NORMAL);
    cv::resizeWindow(windowName, WIDTH, HEIGHT);
    cv::imshow(windowName, img);
    cv::waitKey(0);
#endif
}
