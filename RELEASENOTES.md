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
