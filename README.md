# mulle-gfx

#### 🧰 The amalgamated mulle-gfx libraries

This is an almagamation of [mulle-gfx](//github.com/mulle-gfx) except
[mulle-color](//github.com/mulle-gfx/mulle-color) which needs special treatment.

The advantages of using **mulle-gfx** are:

* compiles faster than the individual component projects
* you only need to link against one library file
* `#include` statements may remain unchanged or simplify to `#include <mulle-gfx/mulle-gfx.h>`




| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/mulle-gfx/mulle-gfx.svg) [![Build Status](https://github.com/mulle-gfx/mulle-gfx/workflows/CI/badge.svg)](//github.com/mulle-gfx/mulle-gfx/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for mulle-gfx](https://deepwiki.com/mulle-gfx/mulle-gfx)




## Documentation & Guides

* [API Summary](asset/dox/api/toc)
* [Coder Guide](asset/howto/coder/mulle-gfx)
* [Debugger Guide](asset/howto/debugger/mulle-gfx)
* [Verifier Guide](asset/howto/verifier/mulle-gfx)

## Usage

One header, one library to link — the whole [mulle-gfx](//github.com/mulle-gfx)
family becomes available, and existing includes keep working:

``` c
#include <mulle-gfx/mulle-gfx.h>

int  main( void)
{
   CGPoint     p = CGPointMakeWithPolarPoint( CAPolarPointMakeWithRotation( 50.0, 0.125));
   CGColor     c = CGColorMakeWithHSVA( 0.6f, 1.0f, 1.0f, 1.0f);
   CGHexColor  h = CGColorGetHexColor( c);
   return( 0);
}
```


### You are here

![Overview](overview.dot.svg)



## Constituents

Add another constituent to the amalgamation with:

``` bash
mulle-sde dependency add --amalgamated \
                         --fetchoptions "clibmode=copy" \
                         --address mulle-gfx/mulle-hexcolor \
                         clib:mulle-gfx/mulle-hexcolor
```

Then edit `mulle-gfx.h` and add the envelope header to the others.


![Overview](overview.dot.svg)

| Constituent                                  | Description
|----------------------------------------------|-----------------------
| [src/mulle-bitmap](https://github.com/mulle-gfx/mulle-bitmap) | 👾 Integer-based bitmap handling
| [src/mulle-color](https://github.com/mulle-gfx/mulle-color) | 🌈 mulle-color converts between color models
| [src/mulle-fparray](https://github.com/mulle-gfx/mulle-fparray) | 🛸 A typed, growable array of floats
| [src/mulle-frame](https://github.com/mulle-gfx/mulle-frame) | 💺 mulle-frame combines mulle-geometry with mulle-bitmap
| [src/mulle-geometry](https://github.com/mulle-gfx/mulle-geometry) | 🔭 Basic geometric types
| [src/mulle-hexcolor](https://github.com/mulle-gfx/mulle-hexcolor) | 🌈 mulle-hexcolor converts between color models
| [src/mulle-layout](https://github.com/mulle-gfx/mulle-layout) | 📏 Rectangle geometry and manual layouting
| [src/mulle-path](https://github.com/mulle-gfx/mulle-path) | 🌀 mulle-path provides arbitrary vector paths
| [src/mulle-quadtree](https://github.com/mulle-gfx/mulle-quadtree) | 🌴 mulle-quadtree for tracking rectangles



## Add

Use [mulle-sde](https://mulle-sde.github.io/) to add mulle-gfx to your project:

``` sh
mulle-sde add github:mulle-gfx/mulle-gfx
```

This library does not include [mulle-atinit](//github.com/mulle-core/mulle-atinit)
and [mulle-atexit](//github.com/mulle-core/mulle-atexit) and
[mulle-testallocator](//github.com/mulle-core/mulle-testallocator). If you
add these libraries, it is important that mulle-core is added before them.

### Add as subproject with cmake

Add [mulle-core](//github.com/mulle-core/mulle-core) and
[mulle-core-all-load](//github.com/mulle-core/mulle-core-all-load) with
[FetchContent](https://cmake.org/cmake/help/latest/module/FetchContent.html):

``` cmake
include( FetchContent)

set( MULLE__CORE_TAG "master" CACHE STRING "branch or tag to fetch mulle-core from")

FetchContent_Declare( MULLE__CORE
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core.git
   GIT_TAG        "${MULLE__CORE_TAG}")
FetchContent_MakeAvailable( MULLE__CORE)

set( MULLE__CORE__ALL__LOAD_TAG "master" CACHE STRING "branch or tag to fetch mulle-core-all-load from")

FetchContent_Declare( MULLE__CORE__ALL__LOAD
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core-all-load.git
   GIT_TAG        "${MULLE__CORE__ALL__LOAD_TAG}")
FetchContent_MakeAvailable( MULLE__CORE__ALL__LOAD)

target_link_libraries( ${PROJECT_NAME} PRIVATE mulle-core-all-load)
```

`FetchContent_MakeAvailable( MULLE__CORE)` must come **before**
`FetchContent_MakeAvailable( MULLE__CORE__ALL__LOAD)`, because mulle-core-all-load depends on
the `mulle-core` target and its headers.

mulle-core-all-load is a **force-linkable** initialization library: it registers
`atinit`/`atexit` callbacks that must end up in your binary even if no symbol of
the library is referenced directly. The target created by
`FetchContent_MakeAvailable` carries the necessary `INTERFACE` force-link options,
so the `target_link_libraries( ${PROJECT_NAME} PRIVATE mulle-core-all-load)` above
is sufficient. When linking mulle-core-all-load as an installed static library
instead, force-link it explicitly:

``` sh
# Linux (GCC/Clang)
-Wl,--whole-archive -lmulle-core-all-load -Wl,--no-whole-archive

# macOS
-force_load libmulle-core-all-load.a

# Windows (MSVC)
/WHOLEARCHIVE:mulle-core-all-load.lib
```

## Install

### Install with mulle-sde

Use [mulle-sde](https://mulle-sde.github.io/) to build and install mulle-gfx and all dependencies:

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



