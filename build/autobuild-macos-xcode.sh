#/bin/zsh

# Set variables

PROJECT_DIRECTORY="$(dirname ${0:a})/.."
GENERATOR="Unix Makefiles"
#GENERATOR="Xcode"
# this is the user's desired build location, and where the binaries go,
# not the build/ directory which is for build scripts (like this one).
BUILD_DIR=$PWD
CMAKE_BUILD_TYPE=Release
CMAKE_BUILD_TYPE=Debug
SOURCE_CMAKELISTS="$PROJECT_DIRECTORY/build/CMakeLists-macos-linux.txt"
DEST_CMAKELISTS="$PROJECT_DIRECTORY/CMakeLists.txt"

# Delete CMakeCache.txt

rm -f "$BUILD_DIR/CMakeCache.txt"

# Generate and build project

echo "\x23 This file was copied from: $SOURCE_CMAKELISTS" > "$DEST_CMAKELISTS"
cat "$SOURCE_CMAKELISTS" >> "$DEST_CMAKELISTS"
cmake -G "$GENERATOR" -S "$PROJECT_DIRECTORY" -B "$BUILD_DIR"
cmake --build "$BUILD_DIR" --config "$CMAKE_BUILD_TYPE"

# Copy fonts

# (Unix Makefiles generator)
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR"
# (Xcode generator)
mkdir -p "$BUILD_DIR/"{Release,Debug}
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Release"
cp "$PROJECT_DIRECTORY/fonts/"*.ttf "$BUILD_DIR/Debug"
