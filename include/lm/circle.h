#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "lm/curve_fitting_template.h"

class CircleFitter : public CurveFittingTemplate {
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

#endif // CIRCLE_FITTER_H
