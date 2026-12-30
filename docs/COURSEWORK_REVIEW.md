# Coursework review

Three original graphics exercises were reviewed: DDA, midpoint line drawing and 2D house geometry. The portfolio edition implements the same concepts with new reusable source and synthetic examples.

| Issue | Improvement |
|---|---|
| DDA slopes divided by dx, including vertical and degenerate lines | Major-axis step count with exact rational sampling |
| Midpoint implementation assumed increasing x and shallow positive slope | All octants, decreasing coordinates and point segments |
| Unchecked input, fixed Windows-specific path and dependencies | Bounded coordinates, portable C++17 core; FreeGLUT build |
| Viewport stretched geometry on resize | Centered square viewport preserving aspect ratio |
| No automated verification | Exhaustive endpoint/shape invariants, sanitizer CI, actual framebuffer smoke tests |
| Separate fixed scenes | Keyboard mode switching, mouse endpoints, reset, 2D house |

Educational scope: the renderer intentionally uses the OpenGL compatibility/FreeGLUT API from the course, not a modern shader pipeline. DDA and midpoint both choose nearest major-axis pixels; exact half-pixel decisions can differ. The 2D house uses simple polygons, not a physically modeled scene. Inputs and examples are synthetic and do not include any assessment or personal information.
