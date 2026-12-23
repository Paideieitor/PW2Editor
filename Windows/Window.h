#ifndef _WINDOW_H
#define _WINDOW_H

#define NULL_MODULE 0
#define WIZARD_MODULE 1
#define ENGINE_MODULE 2

#include <vector>
#include <string>

#include "Externals/glad/glad.h"
#include "Externals/glfw3/glfw3.h"
#include "Externals/imgui/imgui.h"
#include "Externals/imgui/imgui_impl_glfw.h"
#include "Externals/imgui/imgui_impl_opengl3.h"
#include "Externals/imgui/imgui_stdlib.h"

#include "Globals.h"
#include "System.h"

#include "Utils/Internal/Image.h"
#include "Utils/Internal/Palette.h"

class Window
{
public:
	Window();
	virtual ~Window();

	ReturnState Init(int width, int height, const string& name, const string& font, float fontSize);
	ReturnState Update();

    void TextureUpdate(ImTextureID texture, const Image& image, const Palette& palette, u32 palIdx);

protected:
	virtual ReturnState RenderGUI() = 0;

    void StartExplorer(const string& task, bool onlyFolders = true, const string& fileExt = string());

	int width; 
	int height; 
	string name;

	GLFWwindow* window;

	string font;
	float fontSize;

    string explorerPath;

private:
    void Release();

    void RenderExplorer();

    string exploreTask;
    bool onlyFolders;
    string fileExt;
    string layoutFile;
};

#endif // _WINDOW_H

