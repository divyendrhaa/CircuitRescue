# Circuit Clash | Voltage duel

## Play on 64-bit Windows 10 or 11

1. Merge all four member contributions into the same branch, then pull that branch. On a clean Windows 10/11 x64 machine you can play without installing a compiler.
2. Open bin\CircuitClash.exe directly for a console-free launch. The required assets\plan.png file is included. Use a writable folder to store progress.
3. Play.bat checks for all four contributions and keeps errors visible. The included EXE corresponds to the distributed C++ sources. After changing the source, rebuild with build.ps1 and update the tracked executable in the same pull request. See REVIEW-1.md for the demo and team responsibilities.
4. Select Level opens the nine-stage map. Local Duel opens the three independent best-of-three matches. Review plan displays the supplied image.

## Numbered levels

The nine existing boards are ordered by minimum solution cost within each chapter. Lv 1 to 3 teach Power Relay, Lv 4 to 6 use Calibration and Lv 7 to 9 add Neural Chip.

Choose Solo or Two players on Select Level. Finish level becomes active when your solo solution is correct. With two players, each plays the same board once. At least one exact solution unlocks the next level after both turns. If neither solves it, retry. Completed levels can be replayed at any time. The main menu starts or continues the campaign.

Progress is shared on this laptop in bin\CircuitClash-progress.txt next to the EXE. Keep that file if moving the game. If saving fails, extract to a writable folder. Local Duel is always available regardless of progress and keeps its own CSV match history.

## First turn

Try turning the highlighted piece on the animated home screen. In a match the clock starts on Begin. The source sends power to the right. Match the wire ends to light a path to the gold output. An empty socket next to a powered port gets a bright outline.

1. Drag a Straight, Elbow or T-junction from the left tray. Alternatively select a shape once and click empty sockets to place copies.
2. Click an installed tile for a clockwise quarter turn. Drag it to an empty socket to reposition it, or return it to the left tray to recover your stock. Unused T ports are allowed. A lock blocks placement.
3. Green wires show actual power. A voltage match alone cannot win. The gold output must receive power.
4. In Calibration and Neural Chip click voltage cards on the right including at least one red drain. In Neural Chip right-click a powered piece to put the single polarity inverter there. The supply changes from +4 V to -4 V before card adjustments. Right-click again to remove it.

| Level | Goal | Budget |
| --- | --- | --- |
| Power Relay | Deliver the existing 4 V | 30 moves |
| Calibration | Deliver 5, 6 or 7 V depending on the round | 23 moves |
| Neural Chip | Deliver -1, -2 or -3 V with the inverter active | 18 moves |

Each placement, rotation, move, removal, inversion or card toggle costs one move. Undo refunds it. Redo reapplies it. A new move clears redo. Reset clears the circuit and move count. The clock continues during resets, hints and replay. Escape backs out or prompts before leaving play.

Submit locks the turn. An unfinished submission requires confirmation and cannot win. Pass the laptop before Player 2 presses Begin. A fresh board uses the same round seed and a separate clock. Neither player can edit the other's submission. Both players can inspect the same reference replay. For an unaided competition agree to use replay only after the round.

## Winner and history

In Local Duel each circuit is a separate best-of-three match. Two wins finish early. Otherwise after three rounds more wins takes the match. Equal wins draw. Both invalid draws the round. One valid beats one invalid. Times use hundredths of a second.

* Power Relay compares elapsed times at valid submission because the players take turns. Equal times favor fewer installed relays. Otherwise draw.
* Calibration and Neural Chip compare efficiency to two decimal places, then lower time, then fewer relays, then draw.
* For valid boards efficiency = 50 + 30 times optimality ratio + 20 times max(0, 1 - seconds / (2 times par)). Par is 35, 45 or 55 seconds. Ratio is minimum exact move cost divided by actual moves, capped at 1. Each placement already contributes to total move cost. A valid optimum at par scores 90.
* Invalid boards have zero ratio and speed credit. A connected invalid board earns max(0, 50 - 8 times absolute voltage error), capped at 49 for missing constraints. Open boards earn zero. The displayed Power Relay efficiency is informational.
* The result screen shows both records. Completed rounds append to bin\CircuitClash-history.csv in a writable extracted folder. Winner 0 means draw. The on-screen history resets on rematch.

## DAA demonstration

Open DAA audit during a turn or on results. The main menu audit demonstrates Power Relay. Both searches run on the round's starting board. Replay works on separate snapshots and includes each individual placement, dial click, inversion and modifier toggle.

1. DFS explores simple routes on the four-directional grid, using remaining inventory, matching ports and modifier subsets. Every valid network contains a simple path to OUT. Extra branches cannot lower its cost. The inverter can be put on any powered path tile. The search uses the cheapest rotation of each shape that connects a given pair of ports. Moving or removing pieces cannot improve the cost over placing the final pieces directly. The reference replay uses these exact operations. A breadth-first traversal independently checks actual power in the game.
2. Branch and Bound follows the same choices. Its lower bound adds moves spent, Manhattan distance from the next socket to OUT and any mandatory drain and inverter operations still missing. Distance ignores locks and turns so it never overestimates the minimum number of remaining pieces. The search cuts branches when this bound exceeds the budget or reaches the best solution already found.
3. Each recursive call counts as one visit, including a cut. Pruned counts rejected branch roots, not their unvisited descendants. Failed leaves are dead ends or rejected complete assignments. The diagram samples one rejected branch and the best path. Two samples may share a route but differ in dials or modifiers. Times are measured in microseconds and vary by machine. Both solvers must agree on cost before play.
4. With k available wires, at most three forward directions, at most three shapes and m voltage cards, a loose time bound is O(9^k times 2^m). The recursion and plan need O(k + m) space. The fixed board size caps both costs.

## Build and tests

From the extracted folder in PowerShell, run .\build.ps1 then .\run.ps1. Run .\build.ps1 -Test for the portable engine tests. The compiler preference is D:\apps\CodeBlocks\MinGW\bin\g++.exe, then g++ on PATH. Set $env:CXX to a full g++.exe path to override. Use C++17-capable MinGW-w64. Close the game before replacing its executable. If local policy blocks PowerShell, the supplied GUI runs independently. To rebuild from Command Prompt with CodeBlocks:

    set "PATH=D:\apps\CodeBlocks\MinGW\bin;%PATH%"
    if not exist bin mkdir bin
    g++ -std=c++17 -O2 -static -s -mwindows src\main.cpp src\core.cpp src\solver.cpp src\board.cpp src\ui.cpp src\report.cpp -o bin\CircuitClash.exe -lgdiplus -lgdi32 -luser32

If the review image is missing, extract the complete archive again. If Windows reports a blocked file, inspect the source and use your trusted compiler to build locally. No administrator privileges are required.

## Verification and source map

TESTS.txt contains measured portable results. On Linux, sh tests/run-linux.sh compiles the engine and input tests, exercises the shared rendering code with an SVG backend and cleans its temporary output. Windows x64 cross-build used GCC 12 MinGW-w64 with static compiler runtime. The Windows graphics, PowerShell and batch runtime were not executed on a Windows desktop here.

For a Windows smoke test open Play.bat, resize and maximize the window, inspect Project review plan, play one turn, check that the handoff hides the first board, then finish the second turn. Open audit and replay, check the CSV, exit and verify the launcher closes. A separate command window is avoided by launching the EXE directly.

The new board uses 20 octagonal sockets and physical connectors. This revision keeps the C++17 Win32 approach, voltage modifiers, history, three circuit types, cost search and 50/30/20 weighting. It introduces connected routes, fresh boards, validated scoring and isolated replay. The artwork and UI use native GDI+ vector drawing and a double buffer.

* src/core.h and core.cpp define board rules, actions, undo, scoring and replay.
* src/solver.cpp contains the two search modes. src/match.h and history.h manage turns and CSV records.
* src/main.cpp hosts Win32 input and painting. draw.h handles primitives and scaling. ui.h, ui.cpp, board.cpp and report.cpp implement the screens.
* tests/test.cpp covers game rules and both solvers. tests/screens.cpp checks input, screen transitions, coordinate mapping, replay and history export.
