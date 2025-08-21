#include "lm/rectangle.h"
#include <cmath>
#include <vector>
#include <Eigen/Dense>


//step 1: Shift the rectangle to center, dx = (x-xc),dy = (y-yc)
//step 2: rotate by theta(t)  [x',y'] = [[cos t, sin t],[-sin t , cos t]] [dx,dy] 
//step 3: find local;  dx_l = abs(x') - w ,dy_l = abs(y') - h
//step 4: compute residuals r
Eigen::VectorXd RectangleFitter::computeResiduals(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    const std::vector<double>& xData = data.getX();
    const std::vector<double>& yData = data.getY();
    size_t n = data.getSize();

    double x_c = params[0];     // center x
    double y_c = params[1];     // center y
    double w   = params[2] / 2; // half-width
    double h   = params[3] / 2; // half-height
    double theta = params[4]; // rotation angle

    double c = std::cos(theta);
    double s = std::sin(theta);

    double delta = 1.0;  // Huber loss threshold

    Eigen::VectorXd residuals(n);
    for (size_t i = 0; i < n; ++i) {
        
        //step 1:
        double dx = xData[i] - x_c;
        double dy = yData[i] - y_c;

        //step 2 and 3: rotate by theta and find local
        double dx_local = std::abs(c*dx + s*dy) - w;
        double dy_local = std::abs(-s*dx + c*dy) - h;
        
        //step 4:
        double r = std::sqrt(
            std::max(dx_local, 0.0) * std::max(dx_local, 0.0) +
            std::max(dy_local, 0.0) * std::max(dy_local, 0.0)
        );
        
        residuals[i] = r;
        // // Testing Huber loss, I want my framework to be ineherently robust
        // if (r <= delta) {
        //     residuals[i] = 0.5 * r * r;          // Quadratic region/MSE
        // } else {
        //     residuals[i] = delta * (r - 0.5 * delta);  // Linear region/MAE
        // }
    }
    return residuals;
}


// Jacobian of r (distance to rectangle) wrt [x_c, y_c, w, h, theta]:
//
// Let:
//   dx = x - x_c, dy = y - y_c
//   x' = cosθ * dx + sinθ * dy
//   y' = -sinθ * dx + cosθ * dy
//   u = |x'| - w,  v = |y'| - h
//   u₊ = max(u, 0),  v₊ = max(v, 0)
//   sx = sign(x'),  sy = sign(y')
//   r = sqrt(u₊² + v₊²)  [assume r > 0]
//
// Then:
//
// dr/dx_c = (u₊ / r) * sx * (-cosθ)  +  (v₊ / r) * sy * ( sinθ)
// dr/dy_c = (u₊ / r) * sx * (-sinθ)  +  (v₊ / r) * sy * (-cosθ)
// dr/dw   = -u₊ / r
// dr/dh   = -v₊ / r
// dr/dθ   = (u₊ / r) * sx * y'  -  (v₊ / r) * sy * x'
//
// where:
//   dx'/dx_c = -cosθ,    dx'/dy_c = -sinθ,    dx'/dθ = y'
//   dy'/dx_c =  sinθ,    dy'/dy_c = -cosθ,    dy'/dθ = -x'
Eigen::MatrixXd RectangleFitter::computeJacobian(
    const Eigen::VectorXd& params,
    const Data& data
) const {
    const std::vector<double>& xData = data.getX();
    const std::vector<double>& yData = data.getY();
    size_t n = data.getSize();

    double x_c = params[0];
    double y_c = params[1];
    double w   = params[2] / 2;
    double h   = params[3] / 2;
    double theta = params[4];

    double c = std::cos(theta);
    double s = std::sin(theta);

    Eigen::MatrixXd J(n, 5);
    for (size_t i = 0; i < n; ++i) {

        double dx = xData[i] - x_c;
        double dy = yData[i] - y_c;

        double xp = c*dx + s*dy;
        double yp = -s*dx + c*dy;

        double u = std::max(std::abs(xp) - w,0.0);
        double v = std::max(std::abs(yp) - h,0.0);

        double sx = (xp >= 0.0)? 1.0 : -1.0;
        double sy = (yp >= 0.0)? 1.0 : -1.0;

        double r = std::sqrt(u*u + v*v );

        if (r > 0) {
        double dr_dxc = (u / r) * sx * (-c) + (v / r) * sy * (s);
        double dr_dyc = (u / r) * sx * (-s) + (v / r) * sy * (-c);

        double dr_dw = -u / r;
        
        double dr_dh = -v / r;

        double dr_dt = (u / r) * sx * yp - (v / r) * sy * xp;


    
        // Partial derivatives wrt (x_c, y_c, width, height,theta)
        J(i, 0) = dr_dxc;
        J(i, 1) = dr_dyc;
        J(i, 2) = dr_dw;
        J(i, 3) = dr_dh;
        J(i, 4) = dr_dt;
        } else {
            J.row(i).setZero();
        }
    }
    return J;
}
