#include "data_helper/data.h"
#include "data_generator/generator.h"
#include "lm/ellipse.h"
#include "lm/curve_fitting_template.h"
#include "tools/visualiser.h"


#include <iostream>
#include <fstream>
#include <Eigen/Dense>



int main() {
    // Generate synthetic ellipse data
    Data data = Generator::generateEllipse(50, 30, 20, 15, 180, 1000, 2); 


    // Initial guess: [cx, cy, a, b, angle]
    Eigen::VectorXd initParams(5);
    initParams << 40, 25, 18, 12, 25 * M_PI / 180.0;  

    EllipseFitter fitter;

    Eigen::VectorXd params = fitter.fit(data, initParams, 200, 1e-3, 1e-6);

    std::cout << "Estimated Ellipse parameters: ";
    std::cout << "cx=" << params[0] << " cy=" << params[1]
              << " a=" << params[2] << " b=" << params[3]
              << " angle=" << params[4] * 180.0 / M_PI << " deg\n";

    Visualizer::show(data, params, "ellipse", "Ellispse Fit");


    return 0;
}
