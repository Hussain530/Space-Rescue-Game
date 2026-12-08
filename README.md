# Space Rescue: Mission Control (final version)

Turn-based space rescue game in C++11 with SFML 2.6.x. Habib University, OOP course project.
Team: Hussain Tafazzul (Member A), Ayesha Ghazi (Member B).

This is the **final version**: everything in the project proposal is implemented, from the menu to the result screen,
with all three missions, three ships, four hazards, objectives, abort and automated tests (see the Progress list at the bottom).

## How to run

You need **SFML 2.6.x** (SFML 3 will NOT work). Three SFML parts are used: graphics, window, system.

**Windows (MinGW g++, SFML for GCC 13.1.0 MinGW).** Run in PowerShell inside this folder:
```
$sfml = "C:/path/to/SFML-2.6.2"
g++ -std=c++11 (Get-ChildItem src\*.cpp).FullName -o SpaceRescue.exe -I"$sfml/include" -L"$sfml/lib" -lsfml-graphics -lsfml-window -lsfml-system
copy "$sfml\bin\*.dll" .
.\SpaceRescue.exe
```
Your g++ must be the MSVCRT build of GCC 13.1.0 (WinLibs) to match SFML.

**Linux:**
```
sudo apt install libsfml-dev
g++ -std=c++11 src/*.cpp -o SpaceRescue -lsfml-graphics -lsfml-window -lsfml-system
./SpaceRescue
```

**Visual Studio 2022:** add every file in `src/`, link `sfml-graphics.lib; sfml-window.lib; sfml-system.lib`
(Debug: the same with `-d`), copy the SFML `.dll` files next to the `.exe`, and keep the `assets` folder in the project folder.

Always run the game from this folder so it finds `assets/font.ttf`. Every finished mission is added to `mission_log.txt`.

## Automated tests

`tests/RunTests.cpp` checks the game rules without opening a window (astronauts, station, ships, all four hazards, objectives, abort,
Deep Scan, scoring, saving and unlocking, plus about 50,000 checks from bot playthroughs of every mission, ship and route).
No SFML is needed. Run it inside this folder (Linux or Git Bash):
```
g++ -std=c++11 tests/RunTests.cpp $(ls src/*.cpp | grep -v -E "Screen|Button|GameApp|main") -o RunTests
./RunTests
```
It prints `ALL TESTS PASSED` when everything works.

The class diagram is `SpaceRescue_UML.pdf` (5 pages, generated from the real headers). The `sfml-*-2.dll` files are the release SFML libraries,
so a freshly built `SpaceRescue.exe` runs straight from this folder.

## How to play

Pick a mission, a ship and a route. Each turn you do ONE action: **Move, Repair, Refuel (near the depot), Ability, Dock, Abort mission**.
Repair, Refuel and Abort ask "Are you sure?" first. Hazards may appear when you move: brace, dodge or reroute. Dock at the station, choose who to take (the ship has limited seats),
and fly back to Base before the deadline. Click a button or press its number key.

You lose if the hull reaches 0, fuel or oxygen runs out, time runs out, a HIGH priority astronaut is lost, or you abort.
The hazard check is made for the sector where your move ends. Deep Scan (Explorer) shows what waits in the next 3 sectors.
Score = (100 x saved + fuel + oxygen + 5 x turns left - 2 x hull damage) x difficulty multiplier.

## Files (34 classes, one .h and one .cpp each, plus main.cpp and tests/RunTests.cpp)

Every class lives in its own pair of files, and the file names match the class names exactly.

| Author | Classes |
|---|---|
| Hussain Tafazzul | Button, CargoShip, ConfirmScreen, ExplorerShip, HazardScreen, LogScreen, MissionSelectScreen, RescueShip, ShipSelectScreen, SpaceHazard, SpaceStation, Spacecraft, SpacecraftFactory, TurnScreen |
| Ayesha Ghazi | AsteroidField, Astronaut, DebrisStorm, DockingScreen, GameApp, HazardFactory, InstructionsScreen, MenuScreen, MissionFactory, Objective, ResultScreen, RouteScreen, ScoreRecord, ScreenSwitcher, SolarFlare, SystemMalfunction, main.cpp |
| Both (shared) | BriefingScreen, Mission, MissionControl, Screen |

The author of each class is written as `// Author: Name` above the class. Author names are the only comments in the code.

## Where each course requirement is shown

| Requirement | Where |
|---|---|
| Inheritance + polymorphism | `Spacecraft` > `RescueShip`, `CargoShip`, `ExplorerShip`; `SpaceHazard` > `AsteroidField`, `SolarFlare`, `DebrisStorm`, `SystemMalfunction`; `Screen` > 12 screens |
| Abstract classes, virtual functions, `override` | `Spacecraft`, `SpaceHazard`, `Screen`, `ScreenSwitcher` |
| Pointers and `nullptr` | `Spacecraft* ship`, `Astronaut* aboard[]`, `Mission* mission`; hazards act on `Spacecraft*` |
| Operator overloading | `Astronaut::operator==` and `operator<<`; `ScoreRecord::operator<` and `operator==` |
| Function overloading | `refuel()` / `refuel(int)`, `repair()` / `repair(int)`, `addAstronaut(...)` x2, `getAstronaut` const / non-const, `getBestScore` x2 |
| Static members | `Spacecraft::shipsCreated`, `SpaceHazard::hazardsCreated` (shown on the menu) |
| Dynamic memory + destructors | `SpaceStation` owns astronauts, `Mission` owns station and hazard, `MissionControl` owns fleet and mission |
| Composition / aggregation / association | Mission owns station (composition); MissionControl owns ships (aggregation); ship points to astronauts, Mission points to ship (association) |
| Composition (objectives) | `Mission` owns four `Objective` objects that it completes or fails (`Objective` is the proposal's goal class) |
| Factory pattern | `HazardFactory`, `SpacecraftFactory`, `MissionFactory` |
| State pattern | each `Screen` is a state; `GameApp` switches between them |
| SOLID | `Mission` and `MissionControl` have no SFML code (single responsibility); screens depend on the small `ScreenSwitcher` interface, not on `GameApp` (dependency inversion) |
| No global variables | only constants (colours, window size, repair and refuel amounts) |
| File handling | `MissionControl::saveRecord()` and `loadRecords()` use `mission_log.txt` |

## Missions

| Mission | Difficulty | Astronauts | Turns | Routes (sectors, hazard chance) | Unlock |
|---|---|---|---|---|---|
| Station K-17 | Easy x1.0 | 3 | 14 | main 10 / 25%, shortcut 6 / 60% | always open |
| Orbital Lab Theta | Medium x1.5 | 4 | 16 | main 12 / 30%, shortcut 8 / 65% | 200 points on K-17 |
| Deep Space Outpost | Hard x2.0 | 4 | 12 | main 14 / 35%, shortcut 9 / 70% | 250 points on Theta |

Only successful runs count for unlocking. The unlock progress is kept in `mission_log.txt`
(delete that file to start fresh).

## Progress

### Implemented (everything in the proposal)
1. Main menu, instructions, mission log screen, screen navigation (State pattern)
2. All three missions with briefing, difficulty multipliers, unlock system and "Next mission"
3. Three ships: Rescue (Emergency Burn), Cargo (Field Repair), Explorer (Deep Scan: shows the hazards of the next 3 sectors)
4. Route choice: main route (refuel depot) or shortcut (more hazards)
5. Turn-based loop: fuel, oxygen, hull, astronaut air, deadline
6. Four hazards: Asteroid Field, Solar Flare, Debris Storm, System Malfunction, with Brace, Dodge or Reroute
7. Docking and rescue: choose astronauts, seat limit, priorities
8. Repair and refuel (depot near sector 5, limited supplies) with "Are you sure?" confirm screens
9. Abort mission (also with a confirm screen), counted as a failure
10. Objectives (`Objective` class): shown on the briefing, as a live checklist on the turn screen, and on the result screen
11. Win/lose rules, full / partial success, result screen with score breakdown
12. Score formula and mission log saved to `mission_log.txt`
13. Automated tests in `tests/RunTests.cpp`
