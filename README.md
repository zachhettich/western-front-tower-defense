**INTRODUCTION**

The Western Front is a tower defence game where the player must prevent waves of enemies from reaching a target at the end of a predefined path. The player has to places towers along a grid-based map to eliminate incoming enemies before they reach the exit. Enemies spawns come in difficult waves, and defeating them rewards the player with money. This money can be used to buy, sell, and upgrade towers, allowing the player to adapt their strategy as the game progresses.

**INSTRUCTIONS**

To build and run the project, first CMake and wxWidgets have to be installed on your system. Then, running mkdir build, followed by cd build. Inside the build directory, run cmake .. to generate the build files, and then make to compile the project. Once the build is successful, run the executable using ./group36 to launch the game.

**HOW TO PLAY**

Start the game by using the side panel to select a tower type. Click on a valid tile on the grid to place the selected tower. Towers will automatically target and attack enemies within range. As enemies are defeated, you will earn money. This money can be used to place additional towers or upgrade existing ones. After that, click on an existing tower to select it. You can then choose to sell or upgrade it if desired. Enemies spawn in waves and will follow a fixed path toward the exit. 
If an enemy reaches the end, you would lose health. The main goal is to survive all waves by strategically placing and upgrading towers. When your health reaches zero, the game will ends.