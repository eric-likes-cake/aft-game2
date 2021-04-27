#/bin/zsh

# Set variables

PROJECT_DIRECTORY="$(dirname ${0:a})/.."
GENERATOR=Xcode
# this is the user's desired build location, and where the binaries go,
# not the build/ directory which is for build scripts (like this one).
BUILD_DIR=$PWD
CMAKE_BUILD_TYPE=Release
CMAKE_BUILD_TYPE=Debug

# Delete CMakeCache.txt

rm -f "$BUILD_DIR/CMakeCache.txt"

# Generate and build project

cp "$PROJECT_DIRECTORY/build/CMakeLists-macos-linux.txt" "$PROJECT_DIRECTORY/CMakeLists.txt" 
cmake -G "$GENERATOR" -S "$PROJECT_DIRECTORY" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --config "$CMAKE_BUILD_TYPE"

# Copy fonts

mkdir -p "$BUILD_DIR/"{Release,Debug}
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Release"
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Debug"
