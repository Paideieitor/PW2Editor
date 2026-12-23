#include "Windows/Window.h"

#include "Utils/FileUtils.h"

Window::Window()
	: width(0), height(0), name(string()), window(nullptr), font(string()), fontSize(0.0f)
{
}

Window::~Window()
{
	if (window)
		Release();
}

ReturnState Window::Init(int width, int height, const string& name, const string& font, float fontSize)
{
	// Release the previous window before creating a new one
	if (window)
		Release();

    // Initialize GLFW
    glfwInit();

    // Tell GLFW what version of OpenGL we are using 
    // In this case we are using OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Tell GLFW we are using the CORE profile
    // So that means we only have the modern functions
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create a GLFWwindow object
	window = glfwCreateWindow(width, height, name.c_str(), NULL, NULL);
	// Error check if the window fails to create
	if (window == NULL)
	{
		Log(CRITICAL, "GLFW couldn't create the window");
		glfwTerminate();
		return ERROR;
	}

	// Introduce the window into the current context
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	gladLoadGL();
	// Specify the viewport of OpenGL in the Window
	glViewport(0, 0, width, height);

	// Initialize ImGUI
	IMGUI_CHECKVERSION();
    ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	// io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    layoutFile = GetAbsolutePath("Layouts");
    CreateFolder(layoutFile, true);
    layoutFile = PathConcat(layoutFile, name) + ".ini";
    io.IniFilename = layoutFile.c_str();

	// Setup Dear ImGui style
	ImGui::StyleColorsClassic();
	//ImGui::StyleColorsDark();
	//ImGui::StyleColorsLight();

	// When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
	ImGuiStyle& style = ImGui::GetStyle();
	if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		style.WindowRounding = 0.0f;
		style.Colors[ImGuiCol_WindowBg].w = 1.0f;
	}

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	// The default font is MPLUSRounded1c-Bold
	io.Fonts->AddFontFromFileTTF(GetAbsolutePath(font).c_str(), fontSize, nullptr, io.Fonts->GetGlyphRangesDefault());
	io.Fonts->Build();

	this->width = width;
	this->height = height;
	this->name = name;

	this->font = font;
	this->fontSize = fontSize;

	return OK;
}

ReturnState Window::Update()
{
	glfwGetWindowSize(window, &width, &height);

	if (glfwWindowShouldClose(window))
    {
        if (exploreTask.empty())
        {
            return EXIT;
        }
        glfwSetWindowShouldClose(window, 0);
        exploreTask = string();
        explorerPath = string();
    }

	// Poll and handle events (inputs, window resize, etc.)
	// You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
	// - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
	// - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
	// Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
	glfwPollEvents();
	if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
	{
		ImGui_ImplGlfw_Sleep(10);
		return OK;
	}

	// Tell OpenGL a new frame is about to begin
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    ReturnState output = OK;
    if (!exploreTask.empty())
    {
        RenderExplorer();
    }
    else
    {
        output = RenderGUI();
    }

	// Rendering
	ImGui::Render();
	int display_w, display_h;
	glfwGetFramebufferSize(window, &display_w, &display_h);
	glViewport(0, 0, display_w, display_h);
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	// Update and Render additional Platform Windows
	// (Platform functions may change the current OpenGL context, so we save/restore it to make it easier to paste this code elsewhere.
	//  For this specific demo app we could also call glfwMakeContextCurrent(window) directly)
	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		GLFWwindow* backup_current_context = glfwGetCurrentContext();
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
		glfwMakeContextCurrent(backup_current_context);
	}

	glfwSwapBuffers(window);

	return output;
}

void Window::TextureUpdate(ImTextureID texture, const Image& image, const Palette& palette, u32 palIdx)
{
    UNUSED(image); UNUSED(palette); UNUSED(palIdx);

    glBindTexture(GL_TEXTURE_2D, (GLuint)texture);
    u32 x = 0;
    u32 y = 0;
    u32 w = 1;
    u32 h = 1;
    u8 bytes[4] = {0, 255, 0, 255};
    glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Window::Release()
{
    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    width = 0;
    height = 0;
    name = string();

	window = nullptr;

	font = string();
	fontSize = 0.0f;
}

void Window::StartExplorer(const string& task, bool onlyFolders, const string& fileExt) {
    this->exploreTask = task;
    this->onlyFolders = onlyFolders;
    this->fileExt = fileExt;

    explorerPath = GetAbsolutePath(".");
    explorerPath.erase(explorerPath.begin() + explorerPath.size() - 2, explorerPath.end());
}

void Window::RenderExplorer() 
{
    if (!ImGui::IsPopupOpen(exploreTask.c_str())) {
        ImGui::OpenPopup(exploreTask.c_str(), ImGuiPopupFlags_NoReopen);
    }
    if (ImGui::BeginPopupModal(exploreTask.c_str()))
    {

        if (onlyFolders)
        {
            if (ImGui::Button("Select"))
            {
                exploreTask = string();
                NormalizePathSeparator(explorerPath);
                ImGui::CloseCurrentPopup();
                ImGui::EndPopup();
                return;
            }
            ImGui::SameLine();
        }
        if (ImGui::Button("Cancel"))
        {
            exploreTask = string();
            explorerPath = string();
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }

        string newPath = explorerPath;
        if (ImGui::InputText("Path", &newPath, ImGuiInputTextFlags_EnterReturnsTrue))
        {
            if (PathExists(newPath, true))
            {
                explorerPath = newPath;
            }
        }

        vector<string> folder = GetFolderElementList(explorerPath, true);
        bool selected = false;
        if (ImGui::Selectable("..", &selected)) {
            selected = false;
           explorerPath = PathEraseLastName(explorerPath); 
        }
        for (u32 i = 0; i < folder.size(); ++i)
        {
            string newPath = PathConcat(explorerPath, folder[i]);
            bool isFile = IsFilePath(newPath, true);
            if (onlyFolders && isFile) {
                continue;
            }
            if (isFile && !fileExt.empty() && GetFileExtension(newPath) != fileExt)
            {
                continue;
            }
            if (ImGui::Selectable(folder[i].c_str(), &selected, ImGuiSelectableFlags_AllowDoubleClick * isFile))
            {
                selected = false;
                explorerPath = newPath;
                if (isFile)
                {
                    exploreTask = string();
                    NormalizePathSeparator(explorerPath);
                    ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                    return;
                }
            }
        }

        ImGui::EndPopup();
    }
}

