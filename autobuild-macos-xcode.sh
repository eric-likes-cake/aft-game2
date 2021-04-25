#/bin/zsh

# Set variables

PROJECT_DIRECTORY=.
GENERATOR=Xcode
BUILD_DIR=build
CMAKE_BUILD_TYPE=Release
CMAKE_BUILD_TYPE=Debug

# Delete CMakeCache.txt

rm -f "$PROJECT_DIRECTORY/build/CMakeCache.txt"

# Generate and build project

cmake CMakeLists.txt -G "$GENERATOR" -S "$PROJECT_DIRECTORY" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --config "$CMAKE_BUILD_TYPE"

# Copy fonts

mkdir -p build/{Release,Debug}
cp fonts/*.ttf build/Release
cp fonts/*.ttf build/Debug
