# Student Management System

## Development

Open this folder in VS Code and select **Reopen in Container** when prompted.
The dev container includes the C++ toolchain, CMake, and Ninja.

From the project directory, configure and build with:

```sh
cmake --preset devcontainer
cmake --build --preset devcontainer
```

Run the unit tests with:

```sh
ctest --preset devcontainer --output-on-failure
```

Tests use GoogleTest; CMake uses an installed package when available and
otherwise fetches GoogleTest during configuration.

To build and run only one test target:

```sh
cmake --build --preset devcontainer --target student_tests
ctest --test-dir build/$(uname -s) -R '^student_tests$' --output-on-failure
```

Run the program with:

```sh
./build/student_management_system
```
