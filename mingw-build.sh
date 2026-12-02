#!/usr/bin/env bash

SYSTEM="Windows"
CONFIG="Debug"

GLAD_C="Externals/glad/glad.c"
IMGUI_CPP="Externals/imgui/imgui.cpp Externals/imgui/imgui_demo.cpp Externals/imgui/imgui_draw.cpp Externals/imgui/imgui_impl_glfw.cpp Externals/imgui/imgui_impl_opengl3.cpp Externals/imgui/imgui_stdlib.cpp Externals/imgui/imgui_tables.cpp Externals/imgui/imgui_widgets.cpp"

CORE_CPP="System.cpp"
UTILS_CPP="Utils/DataUtils.cpp Utils/StringUtils.cpp Utils/FileUtils.cpp Utils/NDS/NarcUtils.cpp Utils/NDS/Alle5Format.cpp Utils/Internal/KlinFormat.cpp Utils/Internal/KlangFormat.cpp Utils/NDS/NCLRFormat.cpp Utils/Internal/Image.cpp Utils/NDS/NCGRFormat.cpp"
WINDOWS_CPP="Windows/Window.cpp Windows/Wizard.cpp Windows/Engine.cpp Windows/Paint.cpp"
DATA_CPP="Data/Project.cpp Data/Data.cpp Data/PokemonData.cpp Data/ItemData.cpp Data/MoveData.cpp Data/ZoneData.cpp Data/EncounterData.cpp Data/TrainerData.cpp Data/SaveData.cpp"
MODULE_CPP=" Modules/Module.cpp Modules/List.cpp Modules/Pokemon.cpp Modules/Item.cpp Modules/Move.cpp Modules/Encounter.cpp Modules/Trainer.cpp"

COMPILE_FILES="${CORE_CPP} ${UTILS_CPP} ${WINDOWS_CPP} ${DATA_CPP} ${MODULE_CPP} ${GLAD_C} ${IMGUI_CPP}"
# COMPILE_FLAGS="-Wall -Wextra -pedantic -Werror -std=c++17"
COMPILE_FLAGS="-w -std=c++17"

INCLUDE_DIRS="-I. -IExternals"

GLFW_DIR="Externals/glfw3/bin/${SYSTEM}"
GLFW_LIB="glfw3"
LINK_LIBS="-l${GLFW_LIB} -lgdi32 -luser32 -lkernel32 -lshell32 -lole32 -ladvapi32 -lopengl32"
LINK_FLAGS="-static -static-libgcc -static-libstdc++"

LINK_FILES="-L${GLFW_DIR} ${LINK_LIBS} ${LINK_FLAGS}"

mkdir WinRelease
mkdir WinRelease/Patcher
mkdir WinRelease/Patcher/Tools

cp -r Fonts WinRelease/

x86_64-w64-mingw32-g++ PW2Editor.cpp ${COMPILE_FILES} ${INCLUDE_DIRS} ${LINK_FILES} ${COMPILE_FLAGS} -o WinRelease/PW2Editor.exe
x86_64-w64-mingw32-g++ PW2Paint.cpp ${COMPILE_FILES} ${INCLUDE_DIRS} ${LINK_FILES} ${COMPILE_FLAGS} -o WinRelease/PW2Paint.exe
