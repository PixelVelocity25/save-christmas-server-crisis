# Save Christmas · QA report

**Team Pixel Velocity**

**37 cases passed, 0 failed in the baseline run ([`8d9a812721`](https://git.codingburgas.org/VSCPI/computer-science-2026-27-9th-g-save-christmas-challenge-team-pixel-velocity/commit/8d9a8127212f36881611e74382b5baefbb10db2e)).** After fixing OBS-01 ([`2b603f5ea2`](https://git.codingburgas.org/VSCPI/computer-science-2026-27-9th-g-save-christmas-challenge-team-pixel-velocity/commit/2b603f5ea24dc843d19c61c8cde63fdeaf42bef1)), all 14 console cases rerun passed, and the targeted repeat-input checks passed. The post-fix Release build completed without warnings or errors.

## Test plan and environment

| Item | Details |
| --- | --- |
| Tester and date for every case | Codex, automated execution on 2026-12-13 |
| Platform | Windows 11 build 26300, x64, Windows SDK 10.0.26100.0 |
| Game build | CMake, Visual Studio 18 2026 generator, MSVC 19.52.37029.0, C++17, Release. Clean build completed with zero reported warnings or errors. |
| Console cases | TC-01 through TC-14 used the Release executable. A local driver sent Windows console key events, read the screen buffer and checked exit codes. The steps below can also be followed by hand. |
| Replay | TC-15 used a separate local build with the duration temporarily set to five seconds. The shipped game uses 360 seconds. |
| Simulation | TC-16 through TC-37 call the production game and simulation functions directly. Controlled states isolate boundary values. Fixed seeds make the event checks repeatable on the tested compiler. |

## Console checks

Start with the [README build and launch instructions](../README.md). Each menu case starts at the title screen. Restart the executable as needed between cases.

| ID | Area and precondition | Steps and input | Expected | Observed | Status |
| --- | --- | --- | --- | --- | --- |
| TC-01 | Menu validation | Press X | Ignore unknown letter | Help option stayed visible | Passed |
| TC-02 | Menu validation | Press Enter with no selection | Stay in menu | Menu remained visible | Passed |
| TC-03 | Menu validation | Press 9 | Reject out-of-range difficulty | Menu remained visible | Passed |
| TC-04 | Menu validation | Press ! | Ignore punctuation | Menu remained visible | Passed |
| TC-05 | Menu validation | Send 50 Z characters | Remain responsive | Menu stayed open and accepted H next | Passed |
| TC-06 | Menu help | Press lowercase h | Open instructions | Workshop Field Guide appeared | Passed |
| TC-07 | Help open | Press Enter | Return to title | How to play appeared | Passed |
| TC-08 | Menu | Press 1 | Start Normal | Normal dashboard appeared | Passed |
| TC-09 | Menu | Press 2 | Start Overclocked | Overclocked dashboard appeared | Passed |
| TC-10 | Menu | Press 3 | Start Nightmare | Nightmare dashboard appeared | Passed |
| TC-11 | Fresh Normal shift | Press 3 then + | Raise database load by 10 and spend 1 AP | 80% load, 2 AP, 0.42%/s displayed | Passed |
| TC-12 | Warm database after TC-11 | Wait three seconds and press c | Cool selected server | Cool applied message appeared | Passed |
| TC-13 | Normal shift | Press 2 then minus | Lower Firewall load | Lower load applied to Firewall appeared | Passed |
| TC-14 | Menu and active shifts | Press q separately in each | Exit cleanly | Exit code 0 in all four runs | Passed |
| TC-15 | Short test build | Start Nightmare, wait for loss, press Enter then 1 | Start fresh Normal shift in same process | Shift ended, then menu, 22:00, 0% recovery, 3 AP and four healthy servers | Passed |

## Simulation checks

These results come from a local C++ test program that called the game functions directly. The test program compiled with MSVC at `/W4` without warnings. The table records the inputs and results from that run.

All cases use Normal difficulty. Server indices in the C++ tests start at zero. AP means action points.

| ID | Area and precondition | Steps and input | Expected | Observed | Status |
| --- | --- | --- | --- | --- | --- |
| TC-16 | Validation, fresh shift | Raise index −1 and repair index 4 | Reject both without spending AP | Both rejected, 3 AP | Passed |
| TC-17 | Database at 70%, 3 AP | Raise three times and try raising Firewall | Reach 100%, block paid action | 100%, 0 AP, action refused | Passed |
| TC-18 | Database at 100%, 0 AP | Lower eleven times | Stop at zero for free | 0%, last action refused, 0 AP | Passed |
| TC-19 | Empty AP | Advance recharge by 8.5 then 0.5 seconds | First AP at 9 seconds | 0 then 1 AP | Passed |
| TC-20 | 1 AP | Advance recharge by 40 seconds | Cap at 3 and clear timer | 3 AP, timer 0 | Passed |
| TC-21 | Database at 32°C | Cool twice | Floor at 20°C | 20°C, second action refused | Passed |
| TC-22 | Durability 95% | Repair twice | Cap at 100% | 100%, second repair refused | Passed |
| TC-23 | Online database at 90°C, 1 AP | Add 10°C and try restart | Shut down and reject restart | Offline, load 0%, restart refused | Passed |
| TC-24 | Offline, intact, 2 AP | Restart at 81°C then 80°C | Only second attempt succeeds | Online at 50% load, 0 AP | Passed |
| TC-25 | Initial server settings | Calculate recovery rate | 0.53 × 0.70 | 0.371 percentage points/s | Passed |
| TC-26 | Port locked with 4567 | Advance one second, submit empty input then 4568 | Clock advances, recovery blocked, both rejected | 1 second, 0%, still locked | Passed |
| TC-27 | Same lock | Submit 4567 | Clear code and resume | Unlocked, empty code, positive rate | Passed |
| TC-28 | Database at 85°C and 100% durability | Update servers for one second | Gain 0.749°C and lose 1.43725 durability | 85.749°C and 98.56275% | Passed |
| TC-29 | Fresh shifts, seeds 1–32 | Schedule and advance to first event | Delays 30–50 seconds, one message per run, variation | All delays in range, one message each, multiple distinct messages | Passed |
| TC-30 | Destroyed database at start | Advance one second | Immediate loss | Clock stayed at zero, rank F | Passed |
| TC-31 | Midnight, 100% recovered, database online | Set online navigation to 50% load, 80°C, 50% durability | Win at inclusive limits | Victory | Passed |
| TC-32 | TC-31 setup | Reduce recovery to 99.99% | Lose | Loss | Passed |
| TC-33 | TC-31 setup | Take database offline | Lose | Loss | Passed |
| TC-34 | TC-31 setup | Separately try 49% load, 81°C, 49% durability and offline navigation | Lose each time | Four losses | Passed |
| TC-35 | Ready at 359 seconds | Advance five seconds and try lowering load | Stop at midnight and block actions | Victory at 360 seconds, action refused | Passed |
| TC-36 | Winning state | Set all four durability values to 90, 75, 60 then 59% | Ranks S, A, B, C | S, A, B, C | Passed |
| TC-37 | Fresh Normal shift, seed 1 | Advance 360 one-second steps, unlock ports, cool hottest server at 67°C or above, repair when AP is full | Recover all lists and launch | 100% recovery and victory at 360 seconds | Passed |

## Defect log and retesting

| ID | Severity and status | Reproduction and observation | Tracking |
| --- | --- | --- | --- |
| OBS-01 | Low, fixed and verified | Start Nightmare, select Cooling & Power and send seven `-` presses in one grouped Windows event. Before the fix, the load dropped from 70% to 60%. The game now handles the first press and remembers how many presses are left. After the fix, the load reached 0%. | Fix ([`2b603f5ea2`](https://git.codingburgas.org/VSCPI/computer-science-2026-27-9th-g-save-christmas-challenge-team-pixel-velocity/commit/2b603f5ea24dc843d19c61c8cde63fdeaf42bef1)) |
