#include "Editor.h"
#include <glad/glad.h>
#include <filesystem>
#include "../IMGUI_Docking/imgui.h"
#include "../IMGUI_Docking/imgui_impl_sdl3.h"
#include "../IMGUI_Docking/imgui_impl_opengl3.h"
#include "../IMGUI_Docking/ImGuizmo.h"


// =================================================


bool nothing_editor::Editor::Init()
{

    if (!SDL_Init(SDL_INIT_VIDEO))
    {

        SDL_Log("SDL3 init err.: %s", SDL_GetError());
        return false;

    }


    window_ = SDL_CreateWindow("Nothing Editor", ctx_.wWidth, ctx_.wHeight, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);


    if (window_ == NULL)
    {

        SDL_Log("Window creation err.: %s", SDL_GetError());
        SDL_Quit();
        return false;

    }


    glContext_ = SDL_GL_CreateContext(window_);
    SDL_GL_MakeCurrent(window_, glContext_);


    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {

        SDL_Log("Failed to initialize GLAD");
        return false;

    }
    else
    {

        SDL_Log("GLAD initialized successfully");

    }


    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForOpenGL(window_, glContext_);
    ImGui_ImplOpenGL3_Init();


#pragma region CONFIG IMGUI


    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    ImGui::GetIO().IniFilename = "editor.ini";

    
    ImGuiStyle& s = ImGui::GetStyle();


    // Stessi colori del gioco...
    s.Colors[ImGuiCol_WindowBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);
    s.Colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.0f);
    s.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);


    s.Colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 1.0f);
    s.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
    s.Colors[ImGuiCol_ButtonActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


    s.Colors[ImGuiCol_Header] = ImVec4(0.572f, 0.572f, 0.572f, 0.310f);
    s.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
    s.Colors[ImGuiCol_HeaderActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


    s.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.05f, 0.05f, 0.05f, 1.0f);
    s.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
    s.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


    s.Colors[ImGuiCol_FrameBg] = ImVec4(0.320f, 0.320f, 0.320f, 0.540f);
    s.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.458f, 0.458f, 0.458f, 0.786f);
    s.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.692f, 0.692f, 0.692f, 0.682f);


    s.Colors[ImGuiCol_CheckMark] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
    s.Colors[ImGuiCol_SliderGrab] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
    s.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


    s.Colors[ImGuiCol_Tab] = ImVec4(0.320f, 0.320f, 0.320f, 0.540f);
    s.Colors[ImGuiCol_TabHovered] = ImVec4(0.458f, 0.458f, 0.458f, 0.786f);
    s.Colors[ImGuiCol_TabSelected] = ImVec4(0.692f, 0.692f, 0.692f, 0.682f);
    s.Colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.196f, 0.196f, 0.196f, 1.0f);

#pragma endregion


    hierarchy_.ctx_  = &ctx_;
    mapTools_.ctx_   = &ctx_;
    viewport3D_.ctx_ = &ctx_;
    hierarchy_.objProps.ctx_ = &ctx_;


    viewport3D_.Init(); // Costruisce il framebuffer e gli shaders


    keys = SDL_GetKeyboardState(nullptr);


    return true;

}


// =================================================


void nothing_editor::Editor::Run()
{

    while (running_)
    {

        SDL_Event event;


        while (SDL_PollEvent(&event))
        {

            ImGui_ImplSDL3_ProcessEvent(&event);


            switch (event.type)
            {

            case SDL_EVENT_QUIT:
                running_ = false;
                break;

            }

        }


        // Per evtare di rifare la tiritera dell'engine,
        // controlliamo i tasti premuti con SDL_GetKeyboardState (in Editor.Init())
        // e aggiorniamo ad ogni frame
        HandleKeyPress(event);


        viewport3D_.Update3D();


        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        ImGuizmo::BeginFrame();


        ImGui::DockSpaceOverViewport();


        UpdateMainMenuBar();


        mapTools_.Update();
        hierarchy_.Update();
        viewport3D_.Update();


        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


        if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {

            SDL_Window* backup_current_window = SDL_GL_GetCurrentWindow();
            SDL_GLContext backup_current_context = SDL_GL_GetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            SDL_GL_MakeCurrent(backup_current_window, backup_current_context);

        }
        

        SDL_GL_SwapWindow(window_);

    }

}


// =================================================


void nothing_editor::Editor::Shutdown()
{

    SDL_Log("Quitting...");
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();


    SDL_GL_DestroyContext(glContext_);
    SDL_DestroyWindow(window_);
    SDL_Quit();

}


// =================================================


void nothing_editor::Editor::UpdateMainMenuBar()
{

    if (ImGui::BeginMainMenuBar())
    {

        if (ImGui::BeginMenu("File"))
        {

            if (ImGui::MenuItem("New", "Ctrl+N")) { /* ... */ }
            if (ImGui::MenuItem("Open", "Ctrl+O")) { /* ... */ }


            ImGui::Separator();


            if (ImGui::MenuItem("Exit")) { running_ = false; }


            ImGui::EndMenu();

        }


        if (ImGui::BeginMenu("Windows"))
        {


            ImGui::MenuItem("Viewport3D", nullptr, &viewport3D_.enabled);
            ImGui::MenuItem("Scene Hierarchy", nullptr, &hierarchy_.enabled);


            ImGui::EndMenu();

        }


        ImGui::EndMainMenuBar();

    }

}


// =================================================


void nothing_editor::Editor::HandleKeyPress(SDL_Event& evt)
{

    // Reimposta tutte le azioni dei tasti 
    ctx_.moveCamForward  = false;
    ctx_.moveCamBackward = false;
    ctx_.moveCamLeft     = false;
    ctx_.moveCamRight    = false;
    ctx_.rotateCamUp     = false;
    ctx_.rotateCamDown   = false;
    ctx_.rotateCamLeft   = false;
    ctx_.rotateCamRight  = false;


    if (keys[SDL_SCANCODE_W])     { ctx_.moveCamForward  = true; }
    if (keys[SDL_SCANCODE_S])     { ctx_.moveCamBackward = true; }
    if (keys[SDL_SCANCODE_A])     { ctx_.moveCamLeft     = true; }
    if (keys[SDL_SCANCODE_D])     { ctx_.moveCamRight    = true; }
    if (keys[SDL_SCANCODE_UP])    { ctx_.rotateCamUp     = true; }
    if (keys[SDL_SCANCODE_DOWN])  { ctx_.rotateCamDown   = true; }
    if (keys[SDL_SCANCODE_LEFT])  { ctx_.rotateCamLeft   = true; }
    if (keys[SDL_SCANCODE_RIGHT]) { ctx_.rotateCamRight  = true; }

}


// =================================================