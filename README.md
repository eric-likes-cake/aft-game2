# Amazing falling tetromino game
my 2nd attempt making this game. first one was in rust, but i gave up on it. this new one was planned better.
## dependencies
- libsdl2-dev
- libsdl2-ttf-dev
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
If you have a better idea, an improvement for this process, or a good alternative to using cmake, please let me know.
1. Download the development libraries for SDL2 and SDL2_ttf.
https://www.libsdl.org/release/SDL2-devel-2.0.9-VC.zip
https://www.libsdl.org/projects/SDL_ttf/release/SDL2_ttf-devel-2.0.15-VC.zip
2. Unzip them into C:\cpp-libraries or add your location in CMakeLists.txt. The directory structure should look something like this:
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
3. If you're running visual studio 2019, you can double click the `autobuild-windows-vc.bat` file and it might work. If not, please feel free to write your own based on mine.
4. If that works you should now have a solution in the build folder. Open it up and build the project.
5. Copy all the fonts into the directory containing the exe.
6. Copy SDL2.dll, SDL2_ttf.dll, libfreetype-6.dll, and zlib1.dll from C:\cpp-libraries to the directory containing the exe. Or add their location to your path.

### macOS

1. Download the development libraries for SDL2 and SDL_ttf, and install them like the README files suggest.
2. Install Xcode (and any other dependencies) if you haven't already.
3. Open a terminal in the project root directory and run `autobuild-macos-xcode.sh`
