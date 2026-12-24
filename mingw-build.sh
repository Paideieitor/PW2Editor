#!/usr/bin/env bash

NAME="PW2EditorWindows"
SYSTEM="Windows"
CONFIG="Debug"

CTRMAP=../../../CTRMap/CTRMap.jar
PW2BUILDER_DIR=../PW2Builder

GLAD_C="Externals/glad/glad.c"
IMGUI_CPP="Externals/imgui/imgui.cpp Externals/imgui/imgui_demo.cpp Externals/imgui/imgui_draw.cpp Externals/imgui/imgui_impl_glfw.cpp Externals/imgui/imgui_impl_opengl3.cpp Externals/imgui/imgui_stdlib.cpp Externals/imgui/imgui_tables.cpp Externals/imgui/imgui_widgets.cpp"

CORE_CPP="System.cpp"
UTILS_CPP="Utils/DataUtils.cpp Utils/StringUtils.cpp Utils/FileUtils.cpp Utils/NDS/NarcUtils.cpp Utils/NDS/Alle5Format.cpp Utils/Internal/KlinFormat.cpp Utils/Internal/KlangFormat.cpp Utils/NDS/NCLRFormat.cpp Utils/Internal/Image.cpp Utils/NDS/NCGRFormat.cpp"
WINDOWS_CPP="Windows/Window.cpp Windows/Wizard.cpp Windows/Engine.cpp Windows/Paint.cpp"
DATA_CPP="Data/Project.cpp Data/Data.cpp Data/PokemonData.cpp Data/ItemData.cpp Data/MoveData.cpp Data/ZoneData.cpp Data/EncounterData.cpp Data/TrainerData.cpp"
MODULE_CPP=" Modules/Module.cpp Modules/List.cpp Modules/Pokemon.cpp Modules/Item.cpp Modules/Move.cpp Modules/Encounter.cpp Modules/Trainer.cpp"

COMPILE_FILES="${CORE_CPP} ${UTILS_CPP} ${WINDOWS_CPP} ${DATA_CPP} ${MODULE_CPP} ${GLAD_C} ${IMGUI_CPP}"

COMPILE_FLAGS="-w -std=c++20"
GUI_COMPILE_FLAGS="-w -std=c++17"

INCLUDE_DIRS="-I. -IExternals"

GLFW_DIR="Externals/glfw3/bin/${SYSTEM}"
GLFW_LIB="glfw3"
WIN_LIBS="-luser32 -lkernel32 -lshell32 -lole32 -ladvapi32"
GUI_LIBS="-l${GLFW_LIB} -lgdi32 -lopengl32"
LINK_FLAGS="-static -static-libgcc -static-libstdc++"

LINK_FILES="${WIN_LIBS} ${LINK_FLAGS}"
GUI_LINK_FILES="-L${GLFW_DIR} ${WIN_LIBS} ${GUI_LIBS} ${LINK_FLAGS}"

echo "--- PW2Editor Windows Build ---"
mkdir ${NAME}

echo "Loading editor init data"
cp -r Fonts ${NAME}/
cp -r Layouts ${NAME}/

echo "Loading CTRMap"
mkdir ${NAME}/Tools
cp ${CTRMAP} ${NAME}/Tools/CTRMap.jar

echo "Building PW2Builder"
mkdir ${NAME}/Tools/PW2Builder
x86_64-w64-mingw32-g++ ${PW2BUILDER_DIR}/Builder.cpp ${LINK_FILES} ${COMPILE_FLAGS} -o ${NAME}/Tools/PW2Builder/PW2Builder.exe

echo "Building PW2Editor"
x86_64-w64-mingw32-g++ PW2Editor.cpp ${COMPILE_FILES} ${INCLUDE_DIRS} ${GUI_LINK_FILES} ${GUI_COMPILE_FLAGS} -o ${NAME}/PW2Editor.exe
echo "Building PW2Paint"
x86_64-w64-mingw32-g++ PW2Paint.cpp ${COMPILE_FILES} ${INCLUDE_DIRS} ${GUI_LINK_FILES} ${GUI_COMPILE_FLAGS} -o ${NAME}/PW2Paint.exe

echo "Compresing"
zip -r PW2Editor.zip PW2EditorWindows
