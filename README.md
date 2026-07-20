# mulle-gfx

#### 

This is an almagamation of [mulle-gfx](//github.com/mulle-gfx) except
[mulle-color](//github.com/mulle-gfx/mulle-color) which needs special treatment.

The advantages of using **mulle-gfx** are:

* compiles faster than two dozens of individual projects
* you only need to link against one library file
* `#include` statements may remain unchanged or simplify to `#include <mulle-gfx/mulle-gfx.h>`




| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/mulle-gfx/mulle-gfx.svg) [![Build Status](https://github.com/mulle-gfx/mulle-gfx/workflows/CI/badge.svg)](//github.com/mulle-gfx/mulle-gfx/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for mulle-gfx](https://deepwiki.com/mulle-gfx/mulle-gfx)






### You are here

![Overview](overview.dot.svg)



## Constituents

Add another constituent to the amalgamation with:

``` bash
mulle-sde dependency add --amalgamated \
                         --fetchoptions "clibmode=copy" \
                         --address src/mulle-hexcolor \
                         clib:mulle-gfx/mulle-hexcolor
```

Then edit `mulle-gfx.h` and add the envelope header to the others.


![Overview](overview.dot.svg)

| Constituent                                  | Description
|----------------------------------------------|-----------------------
| [mulle-hexcolor](https://github.com/mulle-c/mulle-hexcolor) | 🌈 mulle-hexcolor converts between color models
| [mulle-bitmap](https://github.com/mulle-gfx/mulle-bitmap) | 👾 mulle-bitmap describes and handles... bitmaps
| [mulle-color](https://github.com/mulle-gfx/mulle-color) | 🌈 mulle-color converts between color models
| [mulle-fparray](https://github.com/mulle-gfx/mulle-fparray) | 🛸 mulle-fparray does something
| [mulle-frame](https://github.com/mulle-gfx/mulle-frame) | 💺 mulle-frame combines mulle-geometry with mulle-bitmap
| [mulle-geometry](https://github.com/mulle-gfx/mulle-geometry) | 🔭 Basic geometric types
| [mulle-layout](https://github.com/mulle-gfx/mulle-layout) | 📏 Rectangle geometry and manual layouting
| [mulle-path](https://github.com/mulle-gfx/mulle-path) | 🌀 mulle-path provides arbitrary vector paths
| [mulle-quadtree](https://github.com/mulle-gfx/mulle-quadtree) | 🌴 mulle-quadtree for tracking rectangles



## Add

Use [mulle-sde](//github.com/mulle-sde) to add mulle-gfx to your project:

``` sh
mulle-sde add github:mulle-gfx/mulle-gfx
```

This library does not include [mulle-atinit](//github.com/mulle-core/mulle-atinit)
and [mulle-atexit](//github.com/mulle-core/mulle-atexit) and
[mulle-testallocator](//github.com/mulle-core/mulle-testallocator). If you
add these libraries, it is important that mulle-core is added before them.

## Install

### Install with mulle-sde

Use [mulle-sde](//github.com/mulle-sde) to build and install mulle-gfx and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/mulle-gfx/mulle-gfx/archive/latest.tar.gz
```

### Manual Installation

Download the latest [tar](https://github.com/mulle-gfx/mulle-gfx/archive/refs/tags/latest.tar.gz) or [zip](https://github.com/mulle-gfx/mulle-gfx/archive/refs/tags/latest.zip) archive and unpack it. Then install
**mulle-gfx** into `/usr/local` with [cmake](https://cmake.org):

``` sh
cmake -B build \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      -DCMAKE_PREFIX_PATH=/usr/local \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



