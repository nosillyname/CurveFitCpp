#include "lm/ellipse.h"
#include <Eigen/Dense>
#include <cmath>

//took me a while to get it right
// Residual definition (algebraic distance):
// F(x, y) = (xt^2)/(a^2) + (yt^2)/(b^2) - 1
// where [xt, yt]^T = R(theta)^T * ([x, y]^T - [cx, cy]^T)
// with R(theta) = [cos -sin; sin cos].
Eigen::VectorXd EllipseFitter::computeResiduals(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    const size_t n = data.getSize();

    // Unpack parameters
    double cx     = params[0];
    double cy     = params[1];
    double a    = params[2];
    double b    = params[3];
    double theta = params[4];

    // Small eps to prevent division by zero if params go near 0 during iterations.
    const double eps = 1e-12;
    const double a2  = std::max(a, eps) * std::max(a, eps);
    const double b2  = std::max(b, eps) * std::max(b, eps);

    const double c = std::cos(theta);
    const double s = std::sin(theta);

    Eigen::VectorXd residuals(n);

    const std::vector<double>& X = data.getX();
    const std::vector<double>& Y = data.getY();

    for (size_t i = 0; i < n; ++i) {
        const double dx = X[i] - cx;
        const double dy = Y[i] - cy;

        // Rotate into ellipse-aligned frame
        const double xt =  c * dx + s * dy;
        const double yt = -s * dx + c * dy;

        residuals[i] = (xt * xt) / a2 + (yt * yt) / b2 - 1.0;
    }

    return residuals;
}

// Jacobian of F wrt [a, b, cx, cy, theta]:
// dF/da     = -2 * xt^2 / a^3
// dF/db     = -2 * yt^2 / b^3
// dF/dcx    =  2*xt/a^2 * dxt/dcx + 2*yt/b^2 * dyt/dcx
//           =  2*xt/a^2 * (-c)    + 2*yt/b^2 * ( s)
// dF/dcy    =  2*xt/a^2 * dxt/dcy + 2*yt/b^2 * dyt/dcy
//           =  2*xt/a^2 * (-s)    + 2*yt/b^2 * (-c)
// dF/dtheta =  2*xt/a^2 * dxt/dθ  + 2*yt/b^2 * dyt/dθ
// where
// dxt/dcx = -c,  dxt/dcy = -s,  dxt/dθ = -s*(x-cx) + c*(y-cy)
// dyt/dcx =  s,  dyt/dcy = -c,  dyt/dθ = -c*(x-cx) - s*(y-cy)
Eigen::MatrixXd EllipseFitter::computeJacobian(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    const size_t n = data.getSize();

    // Unpack parameters
    double cx = params[0];
    double cy = params[1];
    double a = params[2];
    double b = params[3];
    double theta = params[4];

    const double eps = 1e-12;
    const double a_safe = std::max(a, eps);
    const double b_safe = std::max(b, eps);
    const double a2  = a_safe * a_safe;
    const double b2  = b_safe * b_safe;
    const double a3  = a_safe * a_safe * a_safe;
    const double b3  = b_safe * b_safe * b_safe;

    const double c = std::cos(theta);
    const double s = std::sin(theta);

    const std::vector<double>& X = data.getX();
    const std::vector<double>& Y = data.getY();

    Eigen::MatrixXd J(n, 5);

    for (size_t i = 0; i < n; ++i) {
        const double dx = X[i] - cx;
        const double dy = Y[i] - cy;

        // Rotated coords
        const double xt =  c * dx + s * dy;
        const double yt = -s * dx + c * dy;

        // Partials wrt a, b
        const double dF_da = -2.0 * (xt * xt) / a3;
        const double dF_db = -2.0 * (yt * yt) / b3;

        // Partials wrt cx, cy
        const double dxt_dcx = -c;
        const double dxt_dcy = -s;
        const double dyt_dcx =  s;
        const double dyt_dcy = -c;

        const double dF_dcx = 2.0 * (xt / a2) * dxt_dcx + 2.0 * (yt / b2) * dyt_dcx;
        const double dF_dcy = 2.0 * (xt / a2) * dxt_dcy + 2.0 * (yt / b2) * dyt_dcy;

        // Partial wrt theta
        const double dxt_dtheta = -s * dx + c * dy;
        const double dyt_dtheta = -c * dx - s * dy;
        const double dF_dtheta = 2.0 * (xt / a2) * dxt_dtheta + 2.0 * (yt / b2) * dyt_dtheta;

        J(i, 0) = dF_dcx;        // dF/dcx
        J(i, 1) = dF_dcy;        // dF/dcy
        J(i, 2) = dF_da;         // dF/da
        J(i, 3) = dF_db;         // dF/db
        J(i, 4) = dF_dtheta;     // dF/dtheta
    }

    return J;
}
