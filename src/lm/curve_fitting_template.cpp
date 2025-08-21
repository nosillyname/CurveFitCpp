// curve_fitting_template.cpp
#include "lm/curve_fitting_template.h"

#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <cmath>
#include <deque>

Eigen::VectorXd CurveFittingTemplate::fit(
    const Data& data,
    Eigen::VectorXd& initialParams,
    int maxIterations,
    double lambda,
    double tol
) {
    Eigen::VectorXd params = initialParams;

    for (int iter = 0; iter < maxIterations; ++iter) {

        // Compute residuals and Jacobian from derived class
        Eigen::VectorXd residuals = computeResiduals(params, data);
        Eigen::MatrixXd J = computeJacobian(params, data);

        // Normal equations with damping (Levenberg–Marquardt step)
        Eigen::MatrixXd H = J.transpose() * J
                          + lambda * Eigen::MatrixXd::Identity(params.size(), params.size());
        Eigen::VectorXd g = J.transpose() * residuals;

        // Solve for update
        Eigen::VectorXd delta = H.ldlt().solve(-g);

        // Apply update
        params += delta;

        // Convergence check
        if (delta.norm() < tol) {
            // Uncomment for debugging
            // std::cout << "Converged after " << iter + 1 << " iterations.\n";
            break;
        }
    }

    return params;
}
