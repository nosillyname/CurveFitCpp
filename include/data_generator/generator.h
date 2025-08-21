#pragma once
#include "data_helper/data.h"

namespace Generator {
    Data generateCircle(double cx, double cy, double r, int n, double noiseStd=0.1);
    Data generateEllipse(double cx, double cy, double a, double b, double theta, int n, double noiseStd=0.1);
    Data generateRectangle(double cx, double cy, double w, double h, double theta, int n, double noiseStd=0.1);
}
