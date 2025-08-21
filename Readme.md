# ShapeFitting

C++ library and test suite for fitting basic geometric shapes (circle, ellipse, rectangle) using Eigen.  
Optional visualization is supported via OpenCV.

---

## Dependencies
- [Eigen3](https://eigen.tuxfamily.org/) (required)
- [OpenCV](https://opencv.org/) (optional, only if `USE_OPENCV=ON`)
- [pkg-config](https://www.freedesktop.org/wiki/Software/pkg-config/) (for locating OpenCV)

---

## Build Instructions

### 'Clone' and enter the repo:

```
git clone https://https://github.com/nosillyname/CurveFitCpp.git
cd CurveFitCpp
```

### Create a 'build' directory:

```
mkdir build && cd build
```
Build with OpenCV (default)

```
cmake .. 
make -j$(nproc)
```
Build without OpenCV

```
cmake .. -DUSE_OPENCV=OFF
make -j$(nproc)
```
If OpenCV is not found when USE_OPENCV=ON, the build will fail with a clear error

### Tests:
Three test executables are provided:

1. circle_test

2. ellipse_test

3. rectangle_test

### Run them from the build/ directory, e.g.:

`./circle_test`
`./ellipse_test`
`./rectangle_test`

When OpenCV is enabled, results will also be visualized.
If OpenCV is disabled, only numerical outputs are shown.


### Notes:
C++17 or newer is required.
OpenCV is optional but recommended if you want to see visual outputs.
