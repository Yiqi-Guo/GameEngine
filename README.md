# CSC581-Yiqi Guo-Personal Game

##### **Preface:**

HM3, HM4, and HM5 are all in one Visual Studio solution (`GameEngine.sln`):

| Project | Type | Description |
|---|---|---|
| `GameEngineLib` | Static library | The game engine (`include/` + `src/`) |
| `Server` / `Client` | Application | Networked platformer (HM3, HM4, HM5 replay) |
| `SnakeGame` | Application | Second game (HM5) |
| `SpaceInvader` | Application | Third game (HM5) |

Third-party libraries (SDL2 2.30.6 and ZeroMQ 4.3.5) are bundled in `Resources/Libs`, and all include/library paths are already configured in the project files, so no manual setup is needed. Compiled executables are not included in this repository; build them as described in [Compiling and Running](#compiling-and-running).

### Description and Instruction:

#### HM3 and HM4:

Files: `Client.exe` and `Server.exe`  (Run the Server first!)

1. Press `Q` to disconnect the client gracefully. (HM3)
2. Approach the left and right boundaries to trigger side-scrolling; (HM3) 
3. Touch the red block or left/right boundary (Death zones) to respawn at the spawn point; (HM3)
4. Press `Left Arrow` and `Right Arrow` to move horizontally; (HM3 & 4)
5. Press `Space` to jump; (HM3 & 4)
6. Quickly double-press `Left Arrow` or `Right Arrow` to perform a dash move. (HM4)

#### HM5:

Files: 

1. Replay Function: `Client.exe` and `Server.exe`  (Run the Server first!)

   Same moving operations as in HM3;

   Press `R` to start recording, `T` to stop recording and `Y` to replay.

2. Second Game: `SnakeGame.exe`
   Press `Up Arrow` ,  `Down Arrow` , `Left Arrow` and `Right Arrow` to move to eat the food. If you hit the wall, the game is over.

3. Third Game: `SpaceInvader.exe` 

   Press `Left Arrow` and `Right Arrow` to move horizontally, and press ` Space` to shoot in order to eliminate aliens. If you fail to eliminate all the aliens before they descend to the spaceship's level, the game is over.

### Compiling and Running

Requirements: Windows and Visual Studio 2022 with the "Desktop development with C++" workload (toolset v143).

#### Step 1: Open the solution

Open `GameEngine.sln` in Visual Studio 2022 and select the **Debug | x64** configuration in the toolbar. (Only Debug | x64 is set up to find the engine library.)

#### Step 2: Build

1. Right click on `GameEngineLib` and select `Build`. Build it first: `SnakeGame` and `SpaceInvader` link against it but are not marked as depending on it in the solution.
2. Then build the game projects, or use `Build` —> `Build Solution`.

All outputs go to `x64\Debug\` in the repository root.

#### Step 3: Copy the runtime DLLs

The executables need these DLLs next to them. Copy them into `x64\Debug\` once:

- `Resources\Libs\SDL2-2.30.6\lib\x64\SDL2.dll`
- `Resources\Libs\ZeroMQ\lib\libzmq-mt-4_3_5.dll`

#### Step 4: Run

Double click the corresponding `.exe` in `x64\Debug\`. For the networked game, start `Server.exe` first, then one or more `Client.exe`.

