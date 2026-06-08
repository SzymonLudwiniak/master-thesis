#include "menu_window/menu_window.hpp"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_opengl3.h"
#include "imgui/imgui_impl_glfw.h"
#include "configuration/configuration.hpp"

namespace mgr {
MenuWindow::MenuWindow(GLFWwindow *window) {
    const char *glsl_version = "#version 460";
    float main_scale =
        ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.MouseDrawCursor = true;
    ImGui::StyleColorsDark();

    ImGuiStyle &style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
    glfwSwapInterval(0);
}

void MenuWindow::draw() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::Begin("INFO\n");
    ImGui::Text("fps: %f", 1.0 / _deltaTime);
    ImGui::Text("%fms", _deltaTime * 1000);
    ImGui::SliderFloat("noise scale", &Configuration::uNoiseScale, 0.0f, 2.0f,
                       "%.2f", ImGuiSliderFlags_ClampOnInput);
    ImGui::SliderFloat("wave height", &Configuration::uWaveHeight, 0.0f, 0.5f,
                       "%.2f", ImGuiSliderFlags_ClampOnInput);

    ImGui::SliderFloat("light direction X", &Configuration::uLightDirection.x,
                       -1.0f, 1.0f, "%.2f", ImGuiSliderFlags_ClampOnInput);
    ImGui::SliderFloat("light direction Z", &Configuration::uLightDirection.z,
                       -1.0f, 1.0f, "%.2f", ImGuiSliderFlags_ClampOnInput);
    ImGui::SliderFloat("uRadiusMultiplier", &Configuration::uRadiusMultiplier,
                       0.1f, 16.0f, "%.2f", ImGuiSliderFlags_ClampOnInput);
    ImGui::SliderFloat("uIntensityTreshold", &Configuration::uIntensityTreshold,
                       0.0f, 1000.0f, "%.2f", ImGuiSliderFlags_ClampOnInput);
    // ImGui::Checkbox("vpl merge", &Configuration::vplMerge);
    ImGui::End();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void MenuWindow::setFps(double deltaTime) { _deltaTime = deltaTime; }
} // namespace mgr