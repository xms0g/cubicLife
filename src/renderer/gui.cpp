#include "gui.hpp"
#include <string>
#include "../../libs/imgui/imgui.h"
#include "../../libs/imgui/imgui_impl_sdl.h"
#include "../../libs/imgui/imgui_impl_opengl3.h"
#include "../../libs/imgui/imgui_internal.h"

Gui::Gui(SDL_Window* window, SDL_GLContext gl_context) {
    // Initialize the ImGui context
    constexpr auto glsl_version = "#version 410";
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    // Setup Platform/Renderer backends
    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

Gui::~Gui() {
    // Clean up ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
}

void Gui::render(bool& stop, bool& next, bool& reset, int& speed) {
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

//    bool show_demo_window = true;
//    ImGui::ShowDemoWindow(&show_demo_window);

    renderControlUI(stop, next, reset, speed);

    //Render ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Gui::renderControlUI(bool& stop, bool& next, bool& reset, int& speed) {
    static int _speed = 1;

    if (ImGui::Begin("Controls")) {
        if (ImGui::Button("Start")) {
            stop = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Stop")) {
            stop = true;
        }
        ImGui::SameLine();
        if (ImGui::Button("Next")) {
            next = true;
        }
        ImGui::SameLine();
        if (ImGui::Button("Reset")) {
            reset = true;
        }
        ImGui::Text("Speed");
        ImGui::SameLine();
        if (ImGui::SliderInt("##", &_speed, 1.0, 10.0)) {
            speed = _speed;
        }
    }
    ImGui::End();
}
