# Amazing falling tetromino game

my 2nd attempt making this game. first one was in rust, but i gave up on it. this new one was planned better.

## dependencies

- SDL2 library
- SDL2_ttf library
- cmake

## Building with cmake

### Ubuntu based linux distros

1. Install the dependencies from your package manager using `sudo apt install libsdl2-dev libsdl2-ttf-dev cmake g++`
2. My build directory is out-of-source to keep the git repository and project files clean :) Run the following commands.

```
mkdir -p ~/builds/aft-game2
cd ~/builds/aft-game2
~/src/aft-game2/build/autobuild-linux.sh
```

### Windows

1. Download the development libraries for SDL2 and SDL2_ttf.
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
3. Copy needed .dll and .lib files into the appropriate named folders in the repository root.
4. Double click the `autobuild-windows-vc.bat` file, (or run it from your desired build location). This should create a solution you can open in visual studio, as well as build the program so you can run it.

### macOS

1. Download the development libraries for SDL2 and SDL_ttf, and install them like the README files suggest.
2. Install Xcode if you haven't already.
3. Open a terminal, navigate to your desired build location, then run `autobuild-macos-xcode.sh` from there.
