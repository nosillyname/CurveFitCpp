#ifndef RECTANGLE_FITTER_H
#define RECTANGLE_FITTER_H

#include "lm/curve_fitting_template.h"

class RectangleFitter : public CurveFittingTemplate {
public:
    Eigen::VectorXd computeResiduals(
        const Eigen::VectorXd& params,
        const Data& data
    ) const override;

    Eigen::MatrixXd computeJacobian(
        const Eigen::VectorXd& params,
        const Data& data
    ) const override;
};

#endif // RECTANGLE_FITTER_H
