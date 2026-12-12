# Articulus – Software Engineer (C++) Assignment

## Overview
This repository contains the C++ / OpenGL (GLUT) implementation for the Articulus Surgical Software Engineer assignment, organized into two independently runnable Visual Studio projects sharing a common grid and geometry layer, plus an optional extra-credit ellipse fitter.

## Folder Structure
- `Common/` – Shared `GridModel` (20×20 grid) and `GeometryUtils` (distance helpers).
- `Problem1_CircleRasterization/` – Interactive mouse-drag circle rasterization with inner/outer bounding circles.
- `Problem2_BestFitCircle/` – Interactive point selection and algebraic least-squares best-fit circle.
- `Extra_Credit/` – `EllipseFitter` for constrained least-squares 2D ellipse fitting.
- `Documentation/` – Algorithm explanations and testing report template.

## Dependencies & Build Instructions
- **IDE:** Visual Studio 2013 or newer (with Desktop development with C++).
- **Libraries:** Provided `glut.h`, `glut32.lib`, and `glut32.dll` (Win32 / x86).
- **Build:**
  1. Open `Problem1_CircleRasterization/Assignment.sln` (or `Problem2_BestFitCircle/Assignment.sln`).
  2. Select `Debug | Win32` or `Release | Win32`.
  3. Build and run (`F5` or `Ctrl+F5`).

## Controls
### Problem 1 – Circle Rasterization
- **Left-Click & Drag:** Set circle center (exact mouse-down position) and preview radius.
- **Release Left Button:** Rasterize circle onto the 20×20 grid (blue points), draw original circle (thick blue), and draw inner/outer bounding circles (thin red).
- **New Drag:** Resets the previous result and starts a new circle.
- **ESC:** Exit.

### Problem 2 – Best-Fit Circle
- **Left-Click:** Toggle nearest grid point between unselected (gray) and selected (blue).
- **`G`:** Compute and display the least-squares best-fit circle.
- **`C`:** Clear all selected points and remove the fitted circle.
- **ESC:** Exit.
