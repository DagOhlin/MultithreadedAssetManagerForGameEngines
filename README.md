# Build Instructions
You need CMake 3.14 or later, and C++ 20 or later.
To build the project, run `./build.bat [--config Release/Debug]`.
To run it, use `./run.bat [--config Release/Debug]`.
Windows and MSVC is required.

To get the game to run you need to skip the package step just press enter
when the yes/no question.

There are two different culling modes, one that showcases the renderer and one that shows the resource replacement. By default it's on the resource replacement showcase, since this makes the memory visualization more interesting. To switch to the renderer showcase, go to Initialize() in renderer.cpp, uncomment the `this->culling.Initialize(...)` line, and comment out the `this->culling.InitializeCircle(...)` line. Also go to game.cpp and comment out `resourceManager.Initialize(renderer.GetDevice(), false, 10);` and uncomment the line below it: `resourceManager.Initialize(renderer.GetDevice(), false, 20);`, which has an asset amount of 20 instead of 10. The renderer needs more assets to not crash.

It is also possible to switch between a first-person and top-down view in order to better visualize the culling. To do this, go to renderer.hpp and set the bool `topDown` to true.