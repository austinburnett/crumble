# Summary

Crumble is a falling-sand system written in C++ and OpenGL, inspired by Noita.

# Building

1. Clone submodules `git submodule update --init`.

1. Build dependencies.
    1. Navigate to glfw submodule. Build it.

1. Execute `cmake -G Ninja -S . -B build`. Then `cmake --build ./build --clean-first`. Note that
Ninja is the preferred generator since it implements the `CMAKE_EXPORT_COMPILE_COMMANDS` option
to better support LSP features while writing code. Other generators may be used depending on
personal preference.

![Demo Image](./Demo_Image.jpg)
