#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H

#include "lm/curve_fitting_template.h"

// Parameters layout (params.size() == 5):
// params[0] = a      (semi-major axis > 0)
// params[1] = b      (semi-minor axis > 0)
// params[2] = cx     (center x)
// params[3] = cy     (center y)
// params[4] = theta  (rotation in radians)
class EllipseFitter : public CurveFittingTemplate {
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

#endif // ELLIPSE_FITTER_H
