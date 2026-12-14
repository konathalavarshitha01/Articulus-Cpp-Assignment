\# Articulus C++ Assignment



\## Project Overview

This project implements two circle-related graphics applications using C++, OpenGL and FreeGLUT.



\## Requirements

\- C++ compiler (G++)

\- OpenGL

\- FreeGLUT

\- Windows with MSYS2 UCRT64



\## Features



\### 1. Circle Rasterization

\- Displays a 20×20 grid of points.

\- Allows users to draw a circle using the mouse.

\- Highlights grid points near the circle circumference.

\- Displays the original circle, inner circle and outer circle.

\- Supports drawing a new circle.



\### 2. Best-Fit Circle

\- Displays a 20×20 grid.

\- Allows users to select and deselect grid points.

\- Calculates a best-fit circle using the selected points.

\- Uses least-squares circle fitting.

\- Solves the resulting equations using Gaussian elimination with partial pivoting.



\## Controls



| Key / Action | Function |

|---|---|

| 1 | Circle Rasterization mode |

| 2 | Best-Fit Circle mode |

| Mouse drag | Draw a circle |

| Mouse click | Select or deselect a point |

| G | Calculate best-fit circle |

| C | Clear selected points |

| Esc | Exit application |



\## Compilation



Open the MSYS2 UCRT64 terminal in the project directory and run:



```bash

g++ main.cpp -o app.exe -lfreeglut -lopengl32 -lglu32

```



\## Run



```bash

./app.exe

```



\## Algorithms



\### Circle Rasterization

The program calculates the distance between the circle centre and each grid point. Points close to the circumference are highlighted.



\### Best-Fit Circle

The program uses algebraic least-squares fitting to estimate the circle parameters from selected points. A 3×3 system of normal equations is solved using Gaussian elimination with partial pivoting.



\## Testing

\- Verified application compilation.

\- Verified 20×20 grid display.

\- Tested mouse-based circle drawing.

\- Tested circumference point highlighting.

\- Tested inner and outer circle display.

\- Tested grid point selection and deselection.

\- Tested best-fit circle calculation using G.

\- Tested clearing selected points using C.



\## Technologies Used

\- C++

\- OpenGL

\- FreeGLUT

\- Least-Squares Method

\- Gaussian Elimination





