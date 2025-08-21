#include "data_helper/data.h"
#include "data_generator/generator.h"
#include "lm/rectangle.h"
#include "lm/curve_fitting_template.h"
#include "tools/visualiser.h"

#include <iostream>
#include <fstream>
#include <Eigen/Dense>



int main() {
    //H ere we generate the syntheic data, refer to the generators
    Data data = Generator::generateRectangle(100, 100, 60, 40, 30, 2000, 0.5);
    

    // Initial guess: [cx, cy, w, h, angle]
    Eigen::VectorXd initParams(5);
    initParams << 90, 90, 20, 20, 25 * M_PI / 180.0;

    RectangleFitter fitter;

    Eigen::VectorXd params = fitter.fit(data, initParams, 200, 1e-3, 1e-6);

    std::cout << "Estimated Rectangle parameters: ";
    std::cout << " cx=" << params[0] << " cy=" << params[1]
              << " w=" << params[2] << " h=" << params[3]
              << " angle=" << params[4] * 180.0 / M_PI << " deg\n";

    Visualizer::show(data, params, "rectangle", "Rectangle Fit");


    return 0;
}
