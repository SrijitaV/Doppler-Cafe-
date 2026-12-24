# The Doppler Café ☕

Take a seat outside a roadside café. An ambulance approaches, its pitch drops as it passes your table, and a witch on a broomstick follows the same laws of physics.

This interactive **C++17 and raylib** simulation lets you change a sound source’s speed and direction, watch the wavefronts spread, and compare the original frequency with what a stationary listener would hear.

## Try this first

1. Let the ambulance pass the café. Watch **HEARD** drop through **700 Hz** as it passes the **YOU** marker.
2. Press **R** while the ambulance is moving away. Watch the pitch jump as it turns back toward you.
3. Hold **Down** until the speed reaches zero. Give the old rings a moment to clear. The new rings share a centre, and **HEARD** matches **SOURCE**.
4. Press **4** to send the witch overhead. Pause with **Space** and compare the gaps between rings ahead of and behind the broom.

## Controls

| Key | Action |
| --- | --- |
| 1 / 2 / 3 / 4 | Select bicycle, car, ambulance or witch |
| Up / Down | Hold to change speed between 0 and 150 m/s |
| R | Reverse direction |
| Space | Pause or resume motion and sound |
| W | Show or hide wavefronts |
| M | Mute or unmute |
| Enter | Replay at the current speed and direction |
| Esc | Exit |

## Build on Windows with VS Code

Open the repository folder in VS Code. The project uses CMake 3.20 or newer. CMake downloads raylib 5.5 from GitHub on first configuration, so you need internet access for that step.

### One-time setup for x64 Windows

Install [MSYS2](https://www.msys2.org/) in its default location. Open **MSYS2 UCRT64** from the Start menu and run the following there.

```bash
pacman -Syu
```

If the update asks you to close the terminal, reopen UCRT64 and run the update again. Then install the compiler and build tools.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

### Build and launch

In **VS Code PowerShell**, run these commands from the folder containing CMakeLists.txt. The first line selects the new tools for this terminal session only. Repeat it when opening a fresh terminal. Adjust the path if you installed MSYS2 elsewhere.

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
g++ --version
cmake --version
ninja --version
cmake -S . -B build-ucrt -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-ucrt
.\build-ucrt\cafe.exe
```

CMake copies `tone.wav` beside the executable. Keep them together. If the window reports “Audio unavailable”, check that file and your audio output device.

### Run the physics checks

From the same PowerShell session, after configuring the build directory, run these commands.

```powershell
g++ -std=c++17 test.cpp -o build-ucrt\physics-test.exe
.\build-ucrt\physics-test.exe
$LASTEXITCODE
```

A successful test run prints no messages and returns exit code 0. The checks cover a stopped source, closest approach, velocity projection and direct motion toward and away from the listener.

## How it works

Every 85 milliseconds, the moving source leaves a ring centred at its emission point. Each ring expands at 343 m/s. The source moves closer to the previous ring’s front edge before it emits again. That is why the rings bunch up ahead of it.

Pitch depends on the component of velocity pointing toward the listener, called radial velocity. For a stationary listener the simulation uses

$$
f_{heard}=f_{source}\frac{343}{343-v_r}
$$

Here $v_r$ is positive on approach and negative on departure. At the closest point on a straight pass, the source moves sideways relative to the listener, so $v_r=0$ even at high speed.

For a 700 Hz source moving directly toward the listener at 40 m/s, the result is about 792.4 Hz. Moving directly away at the same speed gives about 626.9 Hz. The café sits beside the road, so the radial speed during a pass is smaller than the full vehicle speed.

## Prototype scope

One customer passes at a time. Each preset shifts the pitch of a shared test tone. The frequency display shows the calculated target. The rings represent selected wavefronts so they remain visible. Pitch uses the current source position and ignores sound travel delay.

| File | Purpose |
| --- | --- |
| `main.cpp` | Café scene, input, movement, wavefronts, audio and dashboard |
| `physics.hpp` | Radial velocity and Doppler equations |
| `test.cpp` | Standalone physics checks |
| `tone.wav` | Shared audio sample |
| `CMakeLists.txt` | Build configuration and raylib download |

## Ideas for the next version

- Give the bicycle a bell and the ambulance a two-tone siren.
- Plot observed frequency over the last few seconds.
- Account for the time sound takes to reach the listener.

Built with [raylib](https://www.raylib.com/).
