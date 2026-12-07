### HOW TO BUILD AND RUN

1. Install [Conan2](https://docs.conan.io/2/installation.html) package manager in your machine.

    - Recomended to add a **debug** and **release** profiles in your _conan_ setup. [How to](https://docs.conan.io/2/tutorial/consuming_packages/different_configurations.html)

2. Open the terminal in the project root folder.
3. Install dependency packages. [^1]

    `conan install . --build=missing --profile=default`

4. Build the program.[^1]

    `conan build . --build=missing --profile=debug`
    
    [^1]: You can change '--profile' argument to debug/release/default

5. Run the program.
    - On Linux (TODO: UPDATE)

    `./build/Debug/planetas`
    or
    `./build/Release/planetas`

    - On Windows

    `./build/src/game/[PROFILE][^2]/game_launcher.exe`

    [^2]: Change "[PROFILE]" with "Debug" or "Release"
