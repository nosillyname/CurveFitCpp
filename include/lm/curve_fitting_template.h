// curve_fitting_template.h
#ifndef CURVE_FITTING_TEMPLATE_H
#define CURVE_FITTING_TEMPLATE_H

#include <Eigen/Dense>
#include "data_helper/data.h"
#include <algorithm>
#include <cmath>
#include <vector>


class CurveFittingTemplate {
public:
    virtual Eigen::VectorXd computeResiduals(const Eigen::VectorXd& params, const Data& data) const = 0;
    virtual Eigen::MatrixXd computeJacobian(const Eigen::VectorXd& params, const Data& data) const = 0;

    Eigen::VectorXd fit(const Data& data, 
     Eigen::VectorXd& initialParams,
     int maxIterations = 100, 
     double lambda = 1e-5, 
     double tol = 1e-3);
 };

#endif