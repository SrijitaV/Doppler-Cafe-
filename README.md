# The Doppler Café • first playable prototype

Windows prerequisites: Visual Studio 2022 or Build Tools with Desktop development with C++ and CMake tools. Open Developer PowerShell in this extracted folder. The first configure downloads raylib 5.5 from GitHub.

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release
    .\build\Release\cafe.exe

Keep tone.wav beside the executable. CMake copies it during the build.
On Linux with raylib's desktop build prerequisites, run cmake -S . -B build then cmake --build build and ./build/cafe.

## First experiment
Watch the ambulance drive past YOU. Press Space to freeze the rings. Hold Down until speed reaches zero, then resume. After the old rings disappear the new ones share a centre and HEARD equals SOURCE. Hold Up to accelerate and press R to reverse. Earlier rings stay where they were emitted.

1–4 select bicycle, car, ambulance or witch. Enter replays at current speed and direction. W hides rings, M toggles sound, Esc exits.

## Learn the code
1. Find menu in main.cpp. Change the ambulance speed from 40 to 80, rebuild and compare the spacing.
2. Read physics.hpp. dx and dy point from customer to listener. Only velocity along that direction changes pitch. The model uses current position and ignores sound travel delay.
3. Find waves.push_back in main.cpp. The 85 ms interval draws representative fronts, independent of actual acoustic frequency. Try 0.15 seconds.
4. SetMusicPitch scales a shared steady recording measured at about 1046.57 Hz. The dashboard reports the calculated target. Each customer has a different reference pitch. Realistic engines and sirens are future work.

To test the maths separately with GCC use g++ -std=c++17 test.cpp -o check and run check. With Developer PowerShell use cl /std:c++17 /EHsc test.cpp then .\test.exe.
