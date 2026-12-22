# Night City

An animated OpenGL city with a moving camera, stars, streetlights and cars. This macOS copy uses the system OpenGL headers via GLFW and includes the math header needed by the streetlights.

Install a C++17 compiler and GLFW 3. With GLFW installed through Homebrew, run the following from this directory.

```sh
GLFW="$(brew --prefix glfw)"
clang++ -std=c++17 *.cpp -I"$GLFW/include" -L"$GLFW/lib" -lglfw -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo -o night-city
./night-city
```

Press Escape to exit. Requires a desktop display with an OpenGL 2.1 compatibility context. The graphics library is an external dependency and is not included.
