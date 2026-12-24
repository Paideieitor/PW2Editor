# PW2Editor
General CTRMap project editor for Generation 5 Pokémon Games, with [PW2Code](https://github.com/Paideieitor/PW2Code) Code Injection features for White 2
## Features
### Data Editors
- Pokémon Editor
- Item Editor
- Move Editor
- Trainer Editor
- Encounter Editor
### Code Injection
If you are working with a USA dump of Pokémon White 2 Edition, you can access the Patcher menu with the following features:
- Downloading and Updating PW2Code
- Modifying PW2Code settings to customize the features
- Building and Uninstalling PW2Code

## How to Install - Windows
1. Download latest [Java SDK](https://www.oracle.com/java/technologies/downloads/)
2. Download [CTRMap](https://github.com/ds-pokemon-hacking/CTRMap-CE/releases)
3. Download [CTRMapV](https://github.com/ds-pokemon-hacking/CTRMapV/releases)
4. Download [PMC](https://github.com/ds-pokemon-hacking/PMC/releases)
```If you plan on using the Patcher for extra features, make sure to also download the following:
1. Download latest [Git version](https://git-scm.com/downloads)
2. Download [Arm-none-eabi](https://gitlab.arm.com/tooling/gnu-toolchains-for-arm)
If you are unsure how or what to download you should look for the windows hosted toolchains and download the ZIP file that matches your architecture. If that sounds like nonsense [this](https://gitlab.arm.com/api/v4/projects/tooling%2Fgnu-toolchains-for-arm/packages/generic/gnu-toolchain/13.2.Rel1/arm-gnu-toolchain-13.2.Rel1-mingw-w64-i686-arm-none-eabi.zip) is the one I used when testing on Windows.
3. Unzip the file you downloaded in ``PW2EditorWindows/Tools`` 
4. Rename the unziped folder to ``Arm-None-Eabi`` (It's important that the name is exactly this)
```
6. In CTRMap:
    - Install CTRMapV in the ``Global plug-in manager`` or the ``Additional plug-ins`` tab
    - In the "Games" tab use the ``Add a ROM`` button to add the base data of the game you want to modify
    - Create and open the CTRMap project with the game you just created  
_if you will use Code Injection_
    - In the ``Extras`` tab click ``Install/Update PMC`` and select the PMC file you downloaded
7. Open ``PW2Editor.exe``
8. In ``PW2Editor``:
    - Use the ``Load Project`` button and select your CTRMap project
    - Use the ``Open Project`` button to open the project  
_if you will use Code Injection_
    - Click ``Patcher -> Download PW2Code`` to download the patches
    - Click ``Patcher -> Options`` and select the features you would want to inject
    - Click ``Patcher -> Save + Build``

## How to Install - Linux
This guide asumes you have CTRMap running with CTRMap-V and PMC installed (if you want to use the Patcher).
1. You will need the following packages (some names change between package managers, so I won't be specific):
    - GCC C++ compiler: g++
    - Git
    - CMake
If you want to use the Patcher you will also need:
    - Arm-none-eabi toolchain (this is normally comprised by various packages, but installing the gcc package should include them all as dependencies. The C standard could not be included, make sure you have that one aswell)
2. Clone this repositiry: ``git clone git@github.com/Paideieitor/PW2Editor.git`` (this command assumes you have an SSH key with GitHub.com, if you don't want to do that you can use the https URL to clone aswell)
3. Compile the code:
``mkdir build && cd build``
``cmake .. && cd ..``
``cmake --build build``
4. Run the editor:
``./PW2Editor``
