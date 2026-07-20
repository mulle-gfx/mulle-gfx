### 0.7.56


feature: add bitmap image I/O, STB-based resizing, and new geometry/layout APIs

* Add BMP writer and STB-backed read/write/resize for CGBitmap (PNG/JPG output, `_CGBitmapConvertSTB)` — enables reading/writing common image formats and fast resizing.
* Introduce CAAngle/CARotation and related geometry helpers (polar points, quadratics, affine transforms) — simplifies angle/rotation math and normalization for users.
* Add MulleGrid layout and improved quadtree for spatial queries and layout management.
* Add hex color name table and expose bitmap/global symbol macros for proper linking across builds.
