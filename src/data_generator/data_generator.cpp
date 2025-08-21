#include "data_generator/generator.h"
#include <random>
#include <cmath>

namespace Generator {

static std::default_random_engine gen((unsigned) time(nullptr));
static std::normal_distribution<double> noise(0.0, 1.0);

Data generateCircle(double cx, double cy, double r, int n, double noiseStd) {
    std::vector<double> x, y;
    for (int i = 0; i < n; i++) {
        double angle = 2.0 * M_PI * i / n;
        double nx = cx + r * cos(angle) + noiseStd * noise(gen);
        double ny = cy + r * sin(angle) + noiseStd * noise(gen);
        x.push_back(nx);
        y.push_back(ny);
    }
    return Data(x, y);
}

//r1 ,r2 , cx,cy ,angle in radians,number of points, std of noise
Data generateEllipse(double cx, double cy, double a, double b, double theta, int n, double noiseStd) {
    std::vector<double> x, y;
    double cosT = cos(theta), sinT = sin(theta);
    for (int i = 0; i < n; i++) {
        double angle = 2.0 * M_PI * i / n;
        double ex = a * cos(angle);
        double ey = b * sin(angle);
        double nx = cx + ex * cosT - ey * sinT + noiseStd * noise(gen);
        double ny = cy + ex * sinT + ey * cosT + noiseStd * noise(gen);
        x.push_back(nx);
        y.push_back(ny);
    }
    return Data(x, y);
}

Data generateRectangle(double cx, double cy, double w, double h, double theta, int n, double noiseStd) {
    std::vector<double> x, y;
    double cosT = cos(theta), sinT = sin(theta);
    for (int i = 0; i < n; i++) {
        int edge = i % 4;
        double t = (double)(i / 4) / (n / 4);
        double px, py;
        if (edge == 0) { px = -w/2 + t*w; py = -h/2; }
        else if (edge == 1) { px = w/2; py = -h/2 + t*h; }
        else if (edge == 2) { px = w/2 - t*w; py = h/2; }
        else { px = -w/2; py = h/2 - t*h; }

        double nx = cx + px*cosT - py*sinT + noiseStd * noise(gen);
        double ny = cy + px*sinT + py*cosT + noiseStd * noise(gen);
        x.push_back(nx);
        y.push_back(ny);
    }
    return Data(x, y);
}

} // namespace Generator
