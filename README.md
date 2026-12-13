# Save Christmas · Server Crisis

A real-time C++ console game by **Team Pixel Velocity**. It's 22:00 at the North Pole. Santa's gift lists need restoring, and the sleigh launches at midnight. You have **six real minutes** to manage four servers through heat spikes, hardware failures and port locks.

![Workshop dashboard after raising the Main Database load to 80% on Normal](docs/dashboard.png)

## Build and run

Use Windows with a C++17 compiler, the Windows SDK and CMake 3.20 or newer. In Visual Studio or Build Tools, install **Desktop development with C++** and the CMake tools. Open Developer PowerShell in the repository root and run these commands.

```powershell
cmake -S . -B build/game -A x64
cmake --build build/game --config Release
.\build\game\Release\christmas.exe
```

These commands assume the Visual Studio generator. The game uses Windows console input and ANSI colours. Run it in an interactive terminal with room for about 100 columns and 30 rows.

## Play a shift

Choose **1** for Normal, **2** for Overclocked or **3** for Nightmare. Press **H** for the field guide. During a shift, choose a server with **1–4**, then press a command key. You start with three action points (AP). One point returns every 9 seconds on Normal or 9.5 seconds on harder difficulties.

| Key | Action | AP |
| --- | --- | ---: |
| `+` or `=` | Raise load by 10 percentage points | 1 |
| `-` | Lower load by 10 percentage points | 0 |
| `C` | Cool by 35°C, down to 20°C | 1 |
| `R` | Restore up to 20 durability points | 1 |
| `T` | Restart an intact offline server at 80°C or cooler with 50% load | 2 |
| `E` | Open or leave a locked port's code screen | 0 |

Raising database load speeds up recovery and generates more heat. Watch **Cooling & Power** and keep the **Firewall** and **Sleigh Navigation** healthy. Above 80°C, online servers take damage. At 100°C they shut down. If a port locks, enter the four digits shown and press **Enter**. Recovery pauses while the clock keeps running.

At midnight you need **100% recovery**, an **online Main Database** and **ready Sleigh Navigation**. Navigation must be online with at least 50% load and 50% durability, at or below 80°C. Losing all database durability ends the shift immediately.

Press **Enter** on the results screen to return to the menu or **Q** to quit.

## Used Tools

| Tool or technology | How the project uses it |
| --- | --- |
| C++17 and the C++ standard library | Game logic, timing, random events, and text formatting |
| CMake 3.20 or newer | Configures the project and builds the `christmas` executable |
| Visual Studio 2026 Community with the Desktop development with C++ workload | Provides the MSVC compiler, MSBuild, Windows SDK, and bundled CMake used for the Windows x64 build |
| Windows Console API and ANSI escape sequences | Read live keyboard input and draw the terminal interface. The API is supplied by the Windows SDK. |
| Git and [git.codingburgas.org](https://git.codingburgas.org/VSCPI/computer-science-2026-27-9th-g-save-christmas-challenge-team-pixel-velocity) | Track and host the source code |

The game has no third-party library dependencies.

## Team Pixel Velocity

| Contributor | Work in the repository |
| --- | --- |
| bbivanov25 | Game state, initialization, Christmas screens and gameplay balance |
| niyordanov25 | Server simulation, project structure, terminal setup and controls |
| RVVenev25 | Server actions, validation and utility functions |
| MSDzhemil25 | Random events and server failures |

## Documentation

- [QA report and test results](docs/QA.md)
- [Technical documentation](docs/technical/)
- [Presentation](docs/presentation/)