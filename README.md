# Personal Game Engine

##### **Preface:**

I have placed HM3, HM4, and HM5 in the same solution now, so there are quite a few projects involved. Consequently, there are numerous configuration steps required, which increases the likelihood of errors, such as file dependency issues, that might prevent the program from running properly.

 Therefore, for convenience in testing, you can directly run (double-click) the corresponding executable files that I have compiled on my computer for each homework, located in the folder:  `x64\Release\` (in the repository root)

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

### Manual Compiling and Running Using Visual Studio Solution:

#### Step 1: Open (Double Click) the `GameEngine.sln` file with Visual Studio 2022

#### Step 2: Configure the Game Engine

(Paths mentioned below must be typed using the keyboard and selected from the auto-suggested paths; direct copy and paste will not be recognized by Visual Studio! )

1. Under `Solution Explorer` window, right click on `GameEngineLib` and click on `Properties`

2. `VC++ Directories` —> `Include Directories`

​		i. Click the dropdown arrow and select `<Edit...>`

​		ii. Add `..\include`, `..\Resources\Libs\ZeroMQ\include` and `..\Resources\Libs\SDL2-2.30.6\include`

​    		iii. Click Apply

3. `VC++ Directories` —> `Library Directories`

​		i. Click the dropdown arrow and select `<Edit...>` 

​		ii. Add `..\Resources\Libs\ZeroMQ\lib` and `..\Resources\Libs\SDL2-2.30.6\lib\x64`

​    		iii. Click Apply and OK

#### Step 3: Configure the game projects (All other projects except the GameEngine)

For each game project, first repeat the same operations as with the Game Engine before, and then add one additional step as described below.

`Linker` —> `Input` —> `Additional Dependencies`

​		i. Copy and paste: `GameEngineLib.lib;SDL2.lib;SDL2main.lib;libzmq-mt-4_3_5.lib;Shell32.lib`

​		ii. Click Apply and OK

#### Step 4: Compile and run all the game projects

1. Right click on each project and select `Build`;

2. Open the folder and navigate to: `x64\Release` (in the repository root; `x64\Debug` for a Debug build);

3. Double click the corresponding `.exe` file.

