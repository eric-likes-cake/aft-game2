#/bin/zsh

# Set variables

PROJECT_DIRECTORY="$(dirname ${0:a})"
GENERATOR=Xcode
BUILD_DIR=.
CMAKE_BUILD_TYPE=Release
CMAKE_BUILD_TYPE=Debug

# Delete CMakeCache.txt

rm -f "$BUILD_DIR/CMakeCache.txt"

# Generate and build project

cmake "$PROJECT_DIRECTORY/CMakeLists.txt" -G "$GENERATOR" -S "$PROJECT_DIRECTORY" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --config "$CMAKE_BUILD_TYPE"

# Copy fonts

mkdir -p "$BUILD_DIR/"{Release,Debug}
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Release"
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Debug"
