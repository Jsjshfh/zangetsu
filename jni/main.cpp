#include <jni.h>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <cmath>
#include <cstdio>
#include "offsets.hpp"

#define LOG_TAG "Zangetsu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

struct Config {
    bool  esp       = true;
    bool  box       = true;
    bool  hpBar     = true;
    bool  snapline  = true;
    bool  distance  = true;
    float maxDist   = 300.f;
    ImU32 boxColor  = IM_COL32(255, 0, 80, 255);
    ImU32 hpColor   = IM_COL32(0, 255, 120, 255);
    ImU32 lineColor = IM_COL32(255, 255, 255, 180);
};
static Config g_cfg;

namespace Zangetsu {

    // Заглушка: сюда позже идут вызовы IL2CPP (поиск игроков, чтение позиции).
    void RenderESP() {
        if (!g_cfg.esp) return;
        ImDrawList* dl = ImGui::GetBackgroundDrawList();
        ImGuiIO& io   = ImGui::GetIO();

        // Тестовая отрисовка, чтобы убедиться, что ImGui работает поверх игры.
        dl->AddRect(ImVec2(100, 100), ImVec2(180, 260), g_cfg.boxColor, 0.f, 0, 2.f);
        dl->AddLine(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y),
                    ImVec2(140, 180), g_cfg.lineColor, 1.5f);
        dl->AddText(ImVec2(190, 100), IM_COL32_WHITE, "Zangetsu ESP");
    }

    void RenderMenu() {
        ImGui::Begin("Zangetsu");
        ImGui::Checkbox("ESP",       &g_cfg.esp);
        ImGui::Checkbox("Box",       &g_cfg.box);
        ImGui::Checkbox("HP Bar",    &g_cfg.hpBar);
        ImGui::Checkbox("Snapline",  &g_cfg.snapline);
        ImGui::Checkbox("Distance",  &g_cfg.distance);
        ImGui::SliderFloat("Max Dist", &g_cfg.maxDist, 50.f, 500.f);
        ImGui::Text("Standoff 2 | 1.2.0");
        ImGui::End();
    }

} // namespace Zangetsu

// ==== Хук eglSwapBuffers ====
using eglSwapBuffers_t = EGLBoolean(*)(EGLDisplay, EGLSurface);
static eglSwapBuffers_t orig_eglSwapBuffers = nullptr;

static EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    static bool init = false;
    if (!init) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        ImGui_ImplOpenGL3_Init("#version 300 es");
        init = true;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    Zangetsu::RenderMenu();
    Zangetsu::RenderESP();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    return orig_eglSwapBuffers(dpy, surf);
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    LOGI("Zangetsu lib loaded");
    // Перехват eglSwapBuffers — реализация на следующем этапе
    // (через GOT/PLT или PLT-hook).
    return JNI_VERSION_1_6;
}
