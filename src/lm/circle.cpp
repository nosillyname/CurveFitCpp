#include "lm/circle.h"
#include <cmath>

Eigen::VectorXd CircleFitter::computeResiduals(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    Eigen::VectorXd xData = Eigen::Map<const Eigen::VectorXd>(
        data.getX().data(), data.getSize()
    );
    Eigen::VectorXd yData = Eigen::Map<const Eigen::VectorXd>(
        data.getY().data(), data.getSize()
    );

    Eigen::VectorXd dx = xData.array() - params[0];
    Eigen::VectorXd dy = yData.array() - params[1];
    Eigen::VectorXd d  = (dx.array().square() + dy.array().square()).sqrt();

    // Residual = distance from center - radius
    return d.array() - params[2];
}

Eigen::MatrixXd CircleFitter::computeJacobian(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    Eigen::VectorXd xData = Eigen::Map<const Eigen::VectorXd>(
        data.getX().data(), data.getSize()
    );
    Eigen::VectorXd yData = Eigen::Map<const Eigen::VectorXd>(
        data.getY().data(), data.getSize()
    );

    Eigen::VectorXd dx = xData.array() - params[0];
    Eigen::VectorXd dy = yData.array() - params[1];
    Eigen::VectorXd d  = (dx.array().square() + dy.array().square()).sqrt();

    Eigen::MatrixXd J(data.getSize(), 3);
    J.col(0) = -dx.array() / d.array();  // derivative wrt x-center
    J.col(1) = -dy.array() / d.array();  // derivative wrt y-center
    J.col(2).setConstant(-1.0);          // derivative wrt radius
    return J;
}
