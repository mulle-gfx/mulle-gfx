## 0.1.0






* document `stb_image` ``stbi_info2`` family for querying image type, dimensions and flags without decoding
* document ``_CGPathCommandFloats`` helper for walking raw path command arrays
* document `CAQuadraticBezierSplit` for De Casteljau splitting of quadratic Béziers
* note that `CGAffineTransformMakeWithContentMode` now handles non-uniform scaling correctly
* note that `CGRectDivide` treats edge `0` as `CGRectMinXEdge` and asserts on an unrecognized edge, setting both outputs to `CGRectNull`
* clarify that `MulleLayoutGetRemainingRowContentRect` measures from the current row, so it no longer overlaps already placed rows




* Add `CAQuadraticBezierSplit` for De Casteljau splitting of a quadratic Bezier into `[0,t]` and `[t,1]` sub-curves
* Document expanded `CGBitmapEncoding` channel-order and premultiplied-alpha variants, `CGBitmapEncodingNativeARGB32`, the `enum CGBitmapEncodingChannelOrder` type, and the corresponding order/alpha query and conversion functions
* Document `CGBitmapGetRGBABytes` for batch-reading a pixel rectangle as straight RGBA bytes
* Document ``_CGPathCommandFloats`` for looking up a path command's float-array size



* run the behavioral tests of every amalgamated constituent with plain `cmake`/`ctest`, no mulle-sde required
* suite is opt-in via ``-DBUILD_TESTING=ON`` and is never built or registered when mulle-gfx is used as a dependency
* coverage for mulle-bitmap, mulle-color, mulle-geometry, mulle-layout, mulle-path and mulle-quadtree
* vendored `stb_image` bumped to v2.34 and `stb_image_write` to v1.19, adding the ``stbi_info2`` struct API, the ``is_iphone_png`` flag and the ``*_strided`` write functions



feature: add alternate channel-order and premultiplied-alpha bitmap encodings

* new BGRA/ARGB/ABGR byte encodings, premultiplied-alpha variants, and `CGBitmapEncodingNativeARGB32` matching the Cairo ARGB32 memory layout
* `CGBitmapEncodingGetChannelOrder`, `CGBitmapEncodingIsPremultipliedAlpha`, `CGBitmapEncodingWithChannelOrder`, `CGBitmapEncodingWithPremultipliedAlpha`, `CGBitmapEncodingByRemovingPremultipliedAlpha` and `CGBitmapEncodingIsRGBAOrder` helpers
* new `CGBitmapGetRGBABytes` batch pixel read; shuffles channel order and unpremultiplies in integers, clipping the rect without entering the float path
* `CGBitmapWriteToPNGFile` and `CGBitmapWriteToJPGFile` now accept any supported encoding and canonicalize channel order, premultiplied alpha and flipping to straight-alpha RGBA
* new `CAQuadraticBezierSplit` De Casteljau split and `CGPathCalculateSubpathArea` / `CGPathFindSubpathIndices` path helpers
* `CGPathAddArcToPoint` now builds a true tangent arc instead of a center approximation; zero-rotation arcs are treated as full circles
* `CGRectApplyAffineTransformInline` now returns the true bounding box for rotation, skew and mirroring, and `CGAffineTransformMakeRotation` snaps to all four quarter turns
* **behavior change:** `CGPathNearestStrokePoint`'s trailing argument (`radiusFuzz`) is now a full stroke width, tolerance is half of it
* **behavior change:** path area is now signed by winding direction instead of always positive


### 0.0.2






* Describe adding `mulle-path` and its dependencies as git submodules wired up with CMake
* Mention `mulle-sde add github:mulle-gfx/mulle-path`, the ``<mulle-path/mulle-path.h>`` include, and the standard CMake install flow


* **BREAKING** `mulle-path` version macro renamed from ``MULLE__CGPATH_VERSION`` to ``MULLE__PATH_VERSION``
* document `calloc/reallocarray` allocator behavior for ``mulle_stb_allocator`` and ``mulle_stbir_allocator``




* **BREAKING** `mulle-path` version macro renamed from ``MULLE__CGPATH_VERSION`` to ``MULLE__PATH_VERSION``
* document `calloc/reallocarray` allocator behavior for ``mulle_stb_allocator`` and ``mulle_stbir_allocator``



feature: support `add_subdirectory` and `find_package` consumption

* mulle-gfx can now be embedded with `add_subdirectory()` or discovered as an installed dependency via `find_package()`
* dependencies that resolve to cmake targets are re-exported to consumers, preserving whole-archive semantics for force-linked libraries
* fix Windows DLL symbol export under llvm-mingw so amalgamated sub-project symbols are no longer dropped
* embed a UTF-8 activeCodePage manifest in Windows executables so argv and the environment arrive as UTF-8
* adapt the bitmap allocators to the reallocarray allocator callback


* reorganize mulle-gfx for easier cmake inclusion

### 0.7.58


* reorganize mulle-gfx for easier cmake inclusion


### 0.7.57




* negative HSLA hue values now wrap correctly (e.g. -10 becomes 350 instead of 370)
* color (name) parsing no longer depends on mulle-dtostr; replaced with a self-contained locale-independent CSS float parser


* reorganize for easier cmake handling
