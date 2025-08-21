#pragma once
#include <string>
#include <iostream>
#include <Eigen/Dense>
#include "data_helper/data.h"

class Visualizer {
public:
    static void show(const Data& data,
                     const Eigen::VectorXd& params,
                     const std::string& shape,
                     const std::string& windowName = "Visualization");
};
