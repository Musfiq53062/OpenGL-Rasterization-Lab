# OpenGL Rasterization Lab

A modernized educational C++17 implementation of DDA line drawing, generalized midpoint/Bresenham rasterization and square viewport mapping, derived from computer graphics coursework concepts.

The algorithms are pure functions, independent of the graphics API. Integer rational sampling makes DDA deterministic at half-pixel ties; generalized midpoint drawing supports all eight octants. Both handle vertical, horizontal and single-point lines, reversed endpoints and negative coordinates. Input bounds prevent oversized pixel allocations.

## Tests

```sh
make test
make sanitize
```

The tests exhaustively exercise every ordered endpoint pair in a small signed grid and check endpoint inclusion, pixel count, bounds, connectivity, half-pixel accuracy, uniqueness and directional symmetry. The original coursework files and assessment material remain private and unchanged.

**Maintained by Md. Musfiqur Rahman** · [Portfolio](https://musfiq53062.github.io/Portfolio/)
