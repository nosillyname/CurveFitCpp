#include "lm/circle.h"
#include "data_helper/data.h"
#include "data_generator/generator.h"
#include <iostream>
#include <Eigen/Dense>
#include "tools/visualiser.h"


int main() {
    // 1. Generate synthetic circle data
    Data data = Generator::generateCircle(50.0, 50.0, 500, 3000, 10);

    // 2. Initial guess
    Eigen::VectorXd params(3);
    params << 40.0, 40.0, 15.0;

    // 3. Fit
    CircleFitter fitter;
    params = fitter.fit(data, params);

    std::cout << "Fitted circle:\n"
              << "Center (" << params[0] << ", " << params[1] << "), "
              << "Radius = " << params[2] << "\n";

    data.toCSV("circle_data.csv");

    Visualizer::show(data, params, "circle", "Circle Fit");

    return 0;
}
