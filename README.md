# Amazing falling tetromino game

my 2nd attempt making this game. first one was in rust, but i gave up on it. this new one was planned better.

## dependencies

- SDL2 library
- SDL2_ttf library
- cmake

## Building with cmake

### Ubuntu based linux distros

```
# install the dependencies once.
sudo apt install libsdl2-dev libsdl2-ttf-dev
mkdir build
cd build
cmake ..
make
```

### Windows

1. Download the development libraries for SDL2 and SDL2_ttf.
https://www.libsdl.org/release/SDL2-devel-2.0.9-VC.zip
https://www.libsdl.org/projects/SDL_ttf/release/SDL2_ttf-devel-2.0.15-VC.zip
2. Unzip them into C:\cpp-libraries or add your location to `build\CMakeLists-windows.txt`. The directory structure should look something like this:
```
C:\CPP-LIBRARIES
├───SDL2-2.0.9
│   ├───docs
│   ├───include
│   └───lib
│       ├───x64
│       └───x86
└───SDL2_ttf-2.0.15
    ├───include
    └───lib
        ├───x64
        └───x86
```
3. Copy needed DLLs and lib files into the appropriate named folders.
4. Double click the `autobuild-windows-vc.bat` file, (or run it from your desired build location). This should create a solution you can open in visual studio, as well as build the program so you can run it.

### macOS

1. Download the development libraries for SDL2 and SDL_ttf, and install them like the README files suggest.
2. Install Xcode if you haven't already.
3. Open a terminal, navigate to your desired build location, then run `autobuild-macos-xcode.sh` from there.
