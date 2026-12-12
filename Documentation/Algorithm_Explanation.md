# Algorithm Explanation

## 1. Shared 20×20 Grid (`GridModel`)
- Generates 400 evenly spaced points (`ROWS = 20`, `COLS = 20`) centered within the canvas with a 25px margin.
- Each point stores `(row, col, x, y, selected)`.
- Nearest-point lookup uses a linear $O(400)$ scan with a squared-distance threshold (`0.45 * min(spacingX, spacingY)`).

## 2. Problem 1 – Circle Rasterization (`CircleRasterizer`)
- **Center & Radius:** Exact mouse-down `(cx, cy)` is preserved; radius is computed continuously during drag via Euclidean distance $r = \sqrt{(x_2 - x_1)^2 + (y_2 - y_1)^2}$.
- **Point Selection:** For each of the 400 grid points, compute radial error $e = |d - r|$ where $d$ is the distance from the point to `(cx, cy)`. Points with $e \le 0.5 \cdot \max(\text{spacingX}, \text{spacingY})$ are highlighted in blue.
- **Inner & Outer Circles:** Computed as $r_{\text{inner}} = \min(d_i)$ and $r_{\text{outer}} = \max(d_i)$ over all selected points. Empty selections and zero-radius drags are handled safely.

## 3. Problem 2 – Best-Fit Circle (`CircleFitter`)
- **Model:** Algebraic least-squares fitting of $x^2 + y^2 + Ax + By + C = 0$.
- **Numerical Stability:** Points are shifted by their sample mean $(\bar{x}, \bar{y})$ before forming the $3 \times 3$ normal equations.
- **Solver:** Gaussian elimination with partial pivoting. Singular/near-singular systems (`|pivot| < 1e-6`, e.g., collinear or repeated points) are rejected with a descriptive message.
- **Parameter Recovery:** $a = -A/2 + \bar{x}$, $b = -B/2 + \bar{y}$, $r = \sqrt{(A^2 + B^2)/4 - C}$, validated for $r^2 > 0$ and finiteness.

## 4. Extra Credit – Best-Fit Ellipse (`EllipseFitter`)
- Fits $Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0$ subject to the rotation-invariant trace constraint $A + C = 1$ via a $5 \times 5$ linear system, validating $B^2 - 4AC < 0$ and positive semi-axes.
