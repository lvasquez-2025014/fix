
#include "main.h"
#include "AuthClient.hpp"


//using namespace KeyAuth;

std::string name = "Ost_PERSONAL"; // application name. right above the blurred text aka the secret on the licenses tab among other tabs
std::string ownerid = "PFa3QPrl49"; // ownerid, found in account settings. click your profile picture on top right of dashboard and then account settings.
std::string secret = "a82f04c64df053385f3033202d40a76ac8d90840067b658366cd749805c07b29"; // app secret, the blurred text on licenses tab and other tabs
std::string version = "2.0"; // leave alone unless you've changed version on website

//api KeyAuthApp(name, ownerid, secret, version);

class c_datos {
public:

    char Username[255] = "";
    char Password[255] = "";
    char license[255] = "";
    char Key[255] = "";


};

inline c_datos datos;


static const char* KeyName(int vk)
{
    if (vk <= 0 || vk == VK_CANCEL) return "-";
    switch (vk) {
    case VK_LBUTTON:  return "M1";
    case VK_RBUTTON:  return "M2";
    case VK_MBUTTON:  return "M3";
    case VK_XBUTTON1: return "M4";
    case VK_XBUTTON2: return "M5";
    case VK_INSERT:   return "INS";
    case VK_SPACE:    return "SPACE";
    case VK_SHIFT:    return "SHIFT";
    case VK_LSHIFT:   return "LSHIFT";
    case VK_RSHIFT:   return "RSHIFT";
    case VK_CONTROL:  return "CTRL";
    case VK_LCONTROL: return "LCTRL";
    case VK_RCONTROL: return "RCTRL";
    case VK_MENU:     return "ALT";
    case VK_LMENU:    return "LALT";
    case VK_RMENU:    return "RALT";
    case VK_CAPITAL:  return "CAPS";
    case VK_TAB:      return "TAB";
    case VK_ESCAPE:   return "ESC";
    case VK_RETURN:   return "ENTER";
    case VK_BACK:     return "BACK";
    case VK_DELETE:   return "DEL";
    case VK_UP:       return "UP";
    case VK_DOWN:     return "DOWN";
    case VK_LEFT:     return "LEFT";
    case VK_RIGHT:    return "RIGHT";
    case VK_HOME:     return "HOME";
    case VK_END:      return "END";
    case VK_PRIOR:    return "PGUP";
    case VK_NEXT:     return "PGDN";
    default:
        if (vk >= 'A' && vk <= 'Z') {
            static char b[2];
            b[0] = (char)vk; b[1] = 0;
            return b;
        }
        if (vk >= '0' && vk <= '9') {
            static char b[2];
            b[0] = (char)vk; b[1] = 0;
            return b;
        }
        if (vk >= VK_F1 && vk <= VK_F24) {
            static char b[8];
            snprintf(b, sizeof(b), "F%d", vk - VK_F1 + 1);
            return b;
        }
        return "KEY";
    }
}

static bool g_anyKeybindCapturing = false;

static void ClearKeyFromOtherBinds(int key, int* currentPtr)
{
    int* allBinds[] = { &TpWallBind, &SilentAimBind, &AimKillBind, &RageAimBind, &MemoryAimBind, &SpeedRunBind, &TelaParadaBind, &GhostLagKey, &FakeLagKey };
    for (int* ptr : allBinds) {
        if (ptr != currentPtr && *ptr == key) {
            *ptr = 0;
        }
    }
}

static void InlineKeybindChip(const char* id, int* keyPtr)
{
    static std::unordered_map<ImGuiID, bool> capturing;
    static std::unordered_map<ImGuiID, float> captureStart;

    ImGuiID kid = ImGui::GetID(id);
    bool& cap = capturing[kid];
    float& capT = captureStart[kid];

    const char* txt = cap ? "..." : KeyName(*keyPtr);
    ImVec2 ts = ImGui::CalcTextSize(txt);
    float chipW = (ts.x + 14.0f < 36.0f) ? 36.0f : (ts.x + 14.0f);
    float chipH = 18.0f;

    float avail = ImGui::GetContentRegionAvail().x;
    if (avail > chipW) {
        ImGui::SameLine(ImGui::GetCursorPosX() + avail - chipW);
    } else {
        ImGui::SameLine();
    }

    ImVec2 pMin = ImGui::GetCursorScreenPos();
    pMin.y += 1.0f;
    ImVec2 pMax(pMin.x + chipW, pMin.y + chipH);
    ImGui::InvisibleButton(id, ImVec2(chipW, chipH));
    bool hov = ImGui::IsItemHovered();

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 bg = cap ? IM_COL32(74, 158, 255, 55) : (hov ? IM_COL32(45, 52, 66, 255) : IM_COL32(28, 32, 41, 255));
    ImU32 bc = cap ? IM_COL32(74, 158, 255, 255) : (hov ? IM_COL32(95, 130, 185, 255) : IM_COL32(52, 58, 72, 255));
    ImU32 tc = cap ? IM_COL32(74, 158, 255, 255) : (*keyPtr ? IM_COL32(235, 238, 245, 255) : IM_COL32(130, 136, 150, 255));

    dl->AddRectFilled(pMin, pMax, bg, 4.0f);
    dl->AddRect(pMin, pMax, bc, 4.0f, 0, 1.0f);
    dl->AddText(ImVec2(pMin.x + (chipW - ts.x) * 0.5f, pMin.y + (chipH - ts.y) * 0.5f), tc, txt);

    if (cap) {
        g_anyKeybindCapturing = true;
        if (ImGui::IsMouseClicked(0) && hov) {
            cap = false;
        } else {
            float now = (float)GetTickCount64() / 1000.0f;
            for (int key = 0x01; key < 0xFE; key++) {
                if (key == VK_ESCAPE) {
                    if (GetAsyncKeyState(key) & 0x8000) {
                        *keyPtr = 0;
                        cap = false;
                        break;
                    }
                    continue;
                }
                if (key == VK_INSERT || key == VK_DELETE) continue;
                if (key == VK_LBUTTON && (hov || now - capT < 0.35f)) continue;
                if (GetAsyncKeyState(key) & 0x8000) {
                    *keyPtr = key;
                    ClearKeyFromOtherBinds(key, keyPtr);
                    cap = false;
                    break;
                }
            }
        }
    } else if (ImGui::IsItemClicked(0)) {
        cap = true;
        capT = (float)GetTickCount64() / 1000.0f;
        g_anyKeybindCapturing = true;
    }
}

static void HandleHotkeyToggles()
{
    if (g_anyKeybindCapturing) return;
    struct BindEntry { int* key; bool* state; bool wasDown; };
    static BindEntry entries[] = {
        { &SilentAimBind,  &AimbotEnabled,       false },
        { &AimKillBind,    &AimKillEnabled,      false },
        { &RageAimBind,    &RageAimEnabled,      false },
        { &MemoryAimBind,  &MemoryAimEnabled,    false },
        { &SpeedRunBind,   &SpeedRunEnabled,     false },
        { &TelaParadaBind, &TelaParadaEnabled,   false },
        { &GhostLagKey,    &GhostLagEnabled,     false },
        { &FakeLagKey,     &FakeLagEnabled,      false },
        { &TeleSpotBind,   &TeleSpotEnabled,     false },
    };
    for (auto& e : entries) {
        int vk = *e.key;
        if (vk <= 0) {
            e.wasDown = false;
            continue;
        }
        bool isDown = (GetAsyncKeyState(vk) & 0x8000) != 0;
        if (isDown && !e.wasDown) {
            *e.state = !(*e.state);
        }
        e.wasDown = isDown;
    }
}

void ToggleClickability(bool clickable)
{
    if (!hwnd) return;

    LONG_PTR exStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    exStyle |= WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW;
    exStyle = clickable ? (exStyle & ~WS_EX_TRANSPARENT) : (exStyle | WS_EX_TRANSPARENT);
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, exStyle);

    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}


//barra de progreso login

void DrawCircularProgressBar(float progress, float thickness, ImU32 color, const char* label = "Cargando...", ImVec4 textColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f))
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return;


    ImVec2 region_size = ImVec2(250, 250);


    ImVec2 avail = ImGui::GetContentRegionAvail();


    ImVec2 offset = ImVec2((avail.x - region_size.x) * 0.5f, (avail.y - region_size.y) * 1.5f);
    ImGui::SetCursorPos(offset);


    ImGui::InvisibleButton("circle_area", region_size);
    ImVec2 window_pos = ImGui::GetItemRectMin();

    float max_radius = 120.0f;
    float radius = std::min(
        (std::min(region_size.x, region_size.y) - thickness * 2.0f) / 2.0f,
        max_radius
    );


    ImVec2 center = ImVec2(window_pos.x + region_size.x * 0.5f,
        window_pos.y + region_size.y * 0.5f);

    const int num_segments = 100;
    float angle_start = -IM_PI / 2.0f;
    float angle_end = angle_start + (2.0f * IM_PI) * std::clamp(progress, 0.0f, 1.0f);

    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    draw_list->PathClear();

    for (int i = 0; i <= num_segments; ++i)
    {
        float a = angle_start + ((float)i / (float)num_segments) * (angle_end - angle_start);
        draw_list->PathLineTo(ImVec2(center.x + cosf(a) * radius, center.y + sinf(a) * radius));
    }

    draw_list->PathStroke(color, false, thickness);


    ImVec2 text_size = ImGui::CalcTextSize(label);
    ImVec2 text_pos = ImVec2(center.x - text_size.x * 0.5f, center.y - text_size.y * 0.5f);

    draw_list->AddText(text_pos, ImGui::GetColorU32(textColor), label);
}



void SetupImGuiStyle()
{
    // Modern style by LousyBook-01 from ImThemes
    ImGuiStyle& style = ImGui::GetStyle();

    style.Alpha = 1.0f;
    style.DisabledAlpha = 0.3f;
    style.WindowPadding = ImVec2(10.1f, 10.1f);
    style.WindowRounding = 10.3f;
    style.WindowBorderSize = 1.0f;
    style.WindowMinSize = ImVec2(20.0f, 32.0f);
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_Right;
    style.ChildRounding = 8.2f;
    style.ChildBorderSize = 1.0f;
    style.PopupRounding = 10.7f;
    style.PopupBorderSize = 1.0f;
    style.FramePadding = ImVec2(20.0f, 1.5f);
    style.FrameRounding = 4.8f;
    style.FrameBorderSize = 0.0f;
    style.ItemSpacing = ImVec2(9.7f, 5.3f);
    style.ItemInnerSpacing = ImVec2(5.4f, 9.3f);
    style.CellPadding = ImVec2(7.9f, 2.0f);
    style.IndentSpacing = 10.7f;
    style.ColumnsMinSpacing = 6.0f;
    style.ScrollbarSize = 12.1f;
    style.ScrollbarRounding = 20.0f;
    style.GrabMinSize = 10.0f;
    style.GrabRounding = 4.6f;
    style.TabRounding = 4.0f;
    style.TabBorderSize = 0.0f;
   
    style.ColorButtonPosition = ImGuiDir_Right;
    style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
    style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

    style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    style.Colors[ImGuiCol_TextDisabled] = ImVec4(1.0f, 1.0f, 1.0f, 0.3991416f);
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.039215688f, 0.039215688f, 0.039215688f, 0.94f);
    style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(0.050980393f, 0.050980393f, 0.050980393f, 0.94f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.42745098f, 0.42745098f, 0.49803922f, 0.5f);
    style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.42060083f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.14117648f, 0.14117648f, 0.14117648f, 0.4f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.23137255f, 0.23137255f, 0.23137255f, 0.86266094f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.09411765f, 0.09411765f, 0.09411765f, 1.0f);
    style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.2918455f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
    style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.019607844f, 0.019607844f, 0.019607844f, 0.53f);
    style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30980393f, 0.30980393f, 0.30980393f, 1.0f);
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40784314f, 0.40784314f, 0.40784314f, 1.0f);
    style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.50980395f, 0.50980395f, 0.50980395f, 1.0f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.98039216f, 0.25882354f, 0.25882354f, 1.0f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.25882354f, 0.5882353f, 0.98039216f, 1.0f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.0f, 0.0f, 0.5793991f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.09803922f, 0.09803922f, 0.09803922f, 1.0f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(1.0f, 0.23137255f, 0.23137255f, 1.0f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.0f, 0.0f, 0.0f, 0.4549356f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.18039216f, 0.18039216f, 0.18039216f, 0.8f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.9764706f, 0.25882354f, 0.25882354f, 1.0f);
    style.Colors[ImGuiCol_Separator] = ImVec4(0.0f, 0.0f, 0.0f, 0.5f);
    style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 0.78f);
    style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 1.0f);
    style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.2f);
    style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
    style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.95f);
    style.Colors[ImGuiCol_Tab] = ImVec4(0.105882354f, 0.105882354f, 0.105882354f, 1.0f);
    style.Colors[ImGuiCol_TabHovered] = ImVec4(1.0f, 0.3647059f, 0.6745098f, 0.8f);
    style.Colors[ImGuiCol_TabActive] = ImVec4(1.0f, 0.22352941f, 0.22352941f, 1.0f);
    style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.10980392f, 0.16862746f, 0.23921569f, 0.9724f);
    style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
    style.Colors[ImGuiCol_PlotLines] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.42745098f, 0.34901962f, 1.0f);
    style.Colors[ImGuiCol_PlotHistogram] = ImVec4(1.0f, 0.21568628f, 0.21568628f, 1.0f);
    style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.21568628f, 0.69803923f, 1.0f);
    style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(1.0f, 0.23529412f, 0.23529412f, 1.0f);
    style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(1.0f, 0.31764707f, 0.31764707f, 1.0f);
    style.Colors[ImGuiCol_TableBorderLight] = ImVec4(1.0f, 0.5647059f, 0.5647059f, 0.36909872f);
    style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.7254902f, 0.3372549f, 1.0f, 0.0f);
    style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 0.27450982f, 0.27450982f, 0.111588f);
    style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.9764706f, 0.25882354f, 0.25882354f, 1.0f);
    style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
    style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.0f, 0.0f, 0.0f, 0.64377683f);
    style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.46781117f);
    style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.73390555f);
    style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.7982833f);
}

// Main code
static void SafeRunESP()
{
    __try {
        ESP_line();
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}

int maindll()
{

    //KeyAuthApp.init();
    // Make process DPI aware and obtain main monitor scale
    ImGui_ImplWin32_EnableDpiAwareness();
    float main_scale = ImGui_ImplWin32_GetDpiScaleForMonitor(::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY));

    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);


    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
    wc.lpszMenuName = nullptr;
    wc.lpszClassName = L"uwu";
    wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
    RegisterClassExW(&wc);

    hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        wc.lpszClassName, nullptr,
        WS_POPUP,
        0, 0, width, height,
        nullptr, nullptr, wc.hInstance, nullptr
    );

    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }


    // Show the window
    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);



    //stilos para el panel iconos y imagines

  
    // AGREGAR FUENTES
    Inter_S = io.Fonts->AddFontFromMemoryTTF(&Inter_Semmi, sizeof Inter_Semmi, 14.5f, NULL, io.Fonts->GetGlyphRangesCyrillic());
    font2::fuentezada = io.Fonts->AddFontFromMemoryTTF(&Inter_Semmi, sizeof(Inter_Semmi), 10.5f, NULL, io.Fonts->GetGlyphRangesCyrillic());
    font::fuentezada = font2::fuentezada;
    Inter_S_1 = io.Fonts->AddFontFromMemoryTTF(&Inter_Semmi, sizeof Inter_Semmi, 16.f, NULL, io.Fonts->GetGlyphRangesCyrillic());
    Icon_Arrow = io.Fonts->AddFontFromMemoryTTF(&Arrow, sizeof Arrow, 6.f, NULL, io.Fonts->GetGlyphRangesCyrillic());
    ImFont* Nev1 = io.Fonts->AddFontFromMemoryTTF(&Nevan, sizeof Nevan, 25, NULL, io.Fonts->GetGlyphRangesCyrillic());





    if (image2::main == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, main_icon, sizeof(main_icon), &info, pump, &image2::main, 0);
    if (image2::gless == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, glass_icon, sizeof(glass_icon), &info, pump, &image2::gless, 0);
    if (image2::help == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, help_icon, sizeof(help_icon), &info, pump, &image2::help, 0);
    if (image2::settings == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, settings_icon, sizeof(settings_icon), &info, pump, &image2::settings, 0);
    if (image2::panel == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, world_icon, sizeof(world_icon), &info, pump, &image2::panel, 0);
    if (image2::other == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, other_icon, sizeof(other_icon), &info, pump, &image2::other, 0);
    if (image2::save == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, save_icon, sizeof(save_icon), &info, pump, &image2::save, 0);
    if (image2::login111 == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, logintaboxcy666666, sizeof(logintaboxcy666666), &info, pump, &image2::login111, 0);
    if (image2::Register111 == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, registertaboxcy666666, sizeof(registertaboxcy666666), &info, pump, &image2::Register111, 0);
    if (fu1l == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, net2, sizeof(net2), &info, pump, &fu1l, 0);
    if (image2::rayo == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, rayoo, sizeof(rayoo), &info, pump, &image2::rayo, 0);
    if (image2::flecha == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, flechaa, sizeof(flechaa), &info, pump, &image2::flecha, 0);
    if (image2::ancla == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, anclaa, sizeof(anclaa), &info, pump, &image2::ancla, 0);
    if (image2::fastfire == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, fastfiree, sizeof(fastfiree), &info, pump, &image2::fastfire, 0);
    if (image2::tpenemy == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, tpenemyy, sizeof(tpenemyy), &info, pump, &image2::tpenemy, 0);
    if (image2::nieve == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, nievee, sizeof(nievee), &info, pump, &image2::nieve, 0);
    if (image2::ghost == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, ghosst, sizeof(ghosst), &info, pump, &image2::ghost, 0);
    if (image2::ffimagen == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, ffimagen, sizeof(ffimagen), &info, pump, &image2::ffimagen, 0);
    if (image2::ffimagenMAX == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, ffimagenMAX, sizeof(ffimagenMAX), &info, pump, &image2::ffimagenMAX, 0);
    if (image2::ffimagenTELA == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, ffimagenTELA, sizeof(ffimagenTELA), &info, pump, &image2::ffimagenTELA, 0);




    //lamar el boton togle antes del while loop
    ToggleClickability(isClickable);

    // Our state
    bool show_demo_window = true;
    bool show_another_window = false;
    ImVec4 clear_color = ImVec4(0.f, 0.f, 0.f, 0.f);

    // Main loop
    bool done = false;
    while (!done)
    {
        // Poll and handle messages (inputs, window resize, etc.)
        // See the WndProc() function below for our to dispatch events to the Win32 backend.
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;

        // Handle window resize (we don't resize directly in the WM_SIZE handler)
        if (g_ResizeWidth != 0 && g_ResizeHeight != 0)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
            g_ResizeWidth = g_ResizeHeight = 0;
            CreateRenderTarget();
        }



        // Mantener el overlay siempre por encima del emulador (Z-order) y visible
        {
            static auto lastTopmostCheck = std::chrono::steady_clock::now();
            auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTopmostCheck).count() >= 150)
            {
                lastTopmostCheck = now;
                if (hwnd && IsWindow(hwnd))
                {
                    if (!IsWindowVisible(hwnd))
                        ::ShowWindow(hwnd, SW_SHOWNA);
                    ::SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                }
            }
        }

        // aqui llamamos el keybi tecla

        static int KeyHide = VK_INSERT;
        if (GetAsyncKeyState(KeyHide) & 1)
        {
            if (!Verified)
            {
                isClickable = true;
                Main_Window = true;
                ToggleClickability(isClickable);
                Verified = true;
            }
            else
            {
                isClickable = false;
                Main_Window = false;
                ToggleClickability(isClickable);
                Verified = false;
            }


        }

        HandleHotkeyToggles();
        g_anyKeybindCapturing = false;
        NetLagManager::Frame();

        // Hotkey [DELETE]: mata el proceso del emulador y cierra el panel limpiamente
        if (GetAsyncKeyState(VK_DELETE) & 1)
        {
            SilentAimEngine::Stop();
            NetLagManager::StopAll();
            TeleSpotCombo::Stop();
            EnabledEsp = false;

            KillAdbZ();
            KillProcessByFenix(L"HD-Player.exe");
            KillProcessByFenix(L"Bluestacks.exe");
            KillProcessByFenix(L"MSI App Player.exe");
            KillProcessByFenix(L"HD-Adb.exe");
            KillProcessByFenix(L"adb.exe");
            KillProcessByFenix(L"BstkSVC.exe");

            done = true;
            ::PostQuitMessage(0);
            break;
        }



        //// Start the Dear ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        SilentAimEngine::s_menuOpen.store(Main_Window, std::memory_order_relaxed);
        if (EnabledEsp)
        {
            SafeRunESP();
        }

        SetupImGuiStyle();
        ImGuiContext& g = *GImGui;
        ImGuiStyle* style = &ImGui::GetStyle();

        if (Main_Window)
        {

            if (show_login && !loading)
            {
                
                ImGui::SetNextWindowSize(ImVec2(800, 500), ImGuiCond_Always);
                if (ImGui::Begin("login", &open, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
                {

                    if (login)
                    {

                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                        ImGui::SetCursorPos(ImVec2(250, 150));
                        ImGui::BeginChild("ta1", ImVec2(420, 300), false);
                        {
                            static std::atomic<bool> s_authBusy{ false };
                            static std::atomic<int> s_authResult{ 0 };
                            static std::mutex s_authMtx;
                            static std::string s_authStatus;

                            int resNow = s_authResult.exchange(0, std::memory_order_acq_rel);
                            if (resNow == 1) {
                                loading = true;
                                progress1 = 0.0f;
                            }

                            ImGui::InputText("usuario / licencia", datos.Username, sizeof(datos.Username));
                            ImGui::InputText("password", datos.Password, sizeof(datos.Password), ImGuiInputTextFlags_Password);
                            ImGui::SetCursorPos(ImVec2(60, 70));
                            bool busy = s_authBusy.load(std::memory_order_relaxed);
                            if (ImGui::Button(busy ? "Verificando..." : "Login", ImVec2(150, 30)) && !busy)
                            {
                                s_authBusy.store(true, std::memory_order_relaxed);
                                {
                                    std::lock_guard<std::mutex> lk(s_authMtx);
                                    s_authStatus = "Conectando con servidor...";
                                }
                                std::string u = datos.Username;
                                std::string p = datos.Password;
                                std::thread([u, p]() {
                                    std::string msg;
                                    bool ok = AuthClient::Authenticate(u, p, msg);
                                    {
                                        std::lock_guard<std::mutex> lk(s_authMtx);
                                        s_authStatus = msg;
                                    }
                                    s_authResult.store(ok ? 1 : -1, std::memory_order_release);
                                    s_authBusy.store(false, std::memory_order_release);
                                }).detach();
                            }

                            ImGui::SetCursorPos(ImVec2(60, 105));
                            if (ImGui::Button("Registrate", ImVec2(150, 30)) && !busy)
                            {
                                registrard = true;
                                login = false;
                                std::lock_guard<std::mutex> lk(s_authMtx);
                                s_authStatus.clear();
                            }

                            {
                                std::lock_guard<std::mutex> lk(s_authMtx);
                                if (!s_authStatus.empty()) {
                                    ImGui::SetCursorPos(ImVec2(20, 145));
                                    ImVec4 col = (s_authStatus == "Acceso concedido")
                                        ? ImVec4(0.25f, 0.85f, 0.45f, 1.0f)
                                        : (busy ? ImVec4(0.85f, 0.85f, 0.35f, 1.0f) : ImVec4(0.95f, 0.35f, 0.35f, 1.0f));
                                    ImGui::TextColored(col, "%s", s_authStatus.c_str());
                                }
                            }

                        }ImGui::EndChild();
                        ImGui::PopStyleColor();

                       

                    }


                    if(registrard)
                    {


                        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
                        ImGui::SetCursorPos(ImVec2(250, 150));
                        ImGui::BeginChild("ta1", ImVec2(420, 300), false);
                        {
                            static std::atomic<bool> s_regBusy{ false };
                            static std::atomic<int> s_regResult{ 0 };
                            static std::mutex s_regMtx;
                            static std::string s_regStatus;

                            int regNow = s_regResult.exchange(0, std::memory_order_acq_rel);
                            if (regNow == 1) {
                                registrard = false;
                                login = true;
                            }

                            ImGui::InputText("usuario", datos.Username, sizeof(datos.Username));
                            ImGui::InputText("password", datos.Password, sizeof(datos.Password), ImGuiInputTextFlags_Password);
                            ImGui::InputText("licencia", datos.Key, sizeof(datos.Key));

                            ImGui::SetCursorPos(ImVec2(60, 90));
                            bool rBusy = s_regBusy.load(std::memory_order_relaxed);
                            if (ImGui::Button(rBusy ? "Registrando..." : "Registrar", ImVec2(150, 30)) && !rBusy)
                            {
                                s_regBusy.store(true, std::memory_order_relaxed);
                                {
                                    std::lock_guard<std::mutex> lk(s_regMtx);
                                    s_regStatus = "Registrando...";
                                }
                                std::string u = datos.Username;
                                std::string p = datos.Password;
                                std::string k = datos.Key;
                                std::thread([u, p, k]() {
                                    std::string msg;
                                    bool ok = AuthClient::Register(u, p, k, msg);
                                    {
                                        std::lock_guard<std::mutex> lk(s_regMtx);
                                        s_regStatus = msg;
                                    }
                                    s_regResult.store(ok ? 1 : -1, std::memory_order_release);
                                    s_regBusy.store(false, std::memory_order_release);
                                }).detach();
                            }

                            ImGui::SetCursorPos(ImVec2(60, 125));
                            if (ImGui::Button("Volver", ImVec2(150, 26)) && !rBusy)
                            {
                                registrard = false;
                                login = true;
                            }

                            {
                                std::lock_guard<std::mutex> lk(s_regMtx);
                                if (!s_regStatus.empty()) {
                                    ImGui::SetCursorPos(ImVec2(20, 160));
                                    ImVec4 col = (s_regStatus == "Registro exitoso")
                                        ? ImVec4(0.25f, 0.85f, 0.45f, 1.0f)
                                        : (rBusy ? ImVec4(0.85f, 0.85f, 0.35f, 1.0f) : ImVec4(0.95f, 0.35f, 0.35f, 1.0f));
                                    ImGui::TextColored(col, "%s", s_regStatus.c_str());
                                }
                            }
                          
                        }ImGui::EndChild();
                        ImGui::PopStyleColor();


                    }



                }ImGui::End();

            }


            else if (loading && !authenticed)
            {
                // Renderizado ImGui
                if (ImGui::Begin("login", &open, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
                {
                    ImGui::SetCursorPos(ImVec2(0, 160));
                    ImVec4 textoColor = ImVec4(0.3f, 0.6f, 1.0f, 1.0f);

                    DrawCircularProgressBar(progress1, 6.0f, ImGui::GetColorU32(c::main_coCQlor1), "Cargando...", textoColor);


                    ImGui::Dummy(ImVec2(0, 0));

                    progress1 += load_speed * ImGui::GetIO().DeltaTime;
                    if (progress1 >= 1.0f)
                    {
                        loading = false;
                        authenticed = true;
                        show_login = false;
                    }


                }
                ImGui::End();

            }



            if (authenticed)
            {
                ImGui::SetNextWindowSize(ImVec2(540, 380), ImGuiCond_Always);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 12));
                ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 4.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6, 4));
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 6));
                ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.075f, 0.075f, 0.090f, 0.96f));
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.16f, 0.16f, 0.20f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.12f, 0.12f, 0.15f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.16f, 0.16f, 0.20f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.20f, 0.20f, 0.25f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_CheckMark, color_edit4);
                ImGui::PushStyleColor(ImGuiCol_SliderGrab, color_edit4);
                ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, color_edit4);

                ImGuiWindowFlags winFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar;
                if (ImGui::Begin("panel principal", nullptr, winFlags))
                {
                    bool adbOk = EnabledEsp || (EspADB == "The Abd is active!");

                    // Top bar: Tabs + ADB status
                    const char* tabLabels[] = { "Combat", "Aimbot", "Visuals", "Config" };
                    const int tabPages[] = { 0, 1, 2, 6 };
                    for (int i = 0; i < 4; i++) {
                        bool sel = (page == tabPages[i]);
                        ImGui::PushStyleColor(ImGuiCol_Button, sel ? ImVec4(color_edit4.x, color_edit4.y, color_edit4.z, 0.22f) : ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1, 1, 1, 0.07f));
                        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1, 1, 1, 0.12f));
                        ImGui::PushStyleColor(ImGuiCol_Text, sel ? ImVec4(0.95f, 0.95f, 0.98f, 1.0f) : ImVec4(0.55f, 0.57f, 0.63f, 1.0f));
                        if (ImGui::Button(tabLabels[i], ImVec2(60, 22))) {
                            page = tabPages[i];
                            active_tab = page;
                        }
                        ImGui::PopStyleColor(4);
                        if (i < 3) ImGui::SameLine(0, 4);
                    }

                    const char* adbLbl = adbOk ? "ADB: ON" : (adbboton ? "ADB: ..." : "ADB: OFF");
                    ImVec4 adbCol = adbOk ? ImVec4(0.25f, 0.85f, 0.45f, 1.0f) : (adbboton ? ImVec4(0.95f, 0.75f, 0.20f, 1.0f) : ImVec4(0.55f, 0.57f, 0.63f, 1.0f));
                    ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::CalcTextSize(adbLbl).x - 16.0f);
                    ImGui::TextColored(adbCol, "%s", adbLbl);

                    ImGui::Separator();
                    ImGui::Spacing();

                    float colW = (ImGui::GetContentRegionAvail().x - 10.0f) * 0.5f;
                    float colH = ImGui::GetContentRegionAvail().y;

                    if (active_tab == 0)
                    {
                        ImGui::BeginChild("##c_left", ImVec2(colW, colH), true);
                        {
                            if (ImGui::Button(adbOk ? "Reconnect ADB" : "Connect ADB", ImVec2(-1, 24)))
                            {
                                adbboton = true;
                                initOffsets(0);
                                std::thread([]() {
                                    hdPlayerWindow = INJECTESPADB();
                                    while (EspADB != "The Abd is active!");
                                    EnabledEsp = true;
                                    
                                }).detach();
                            }
                            ImGui::Spacing();
                            ImGui::Checkbox("No Recoil", &NoRecoil);
                            ImGui::Checkbox("No Reload", &noreloadpro);
                            ImGui::Checkbox("Cooldown Reduction", &CooldownReduction);
                            ImGui::Checkbox("Speed Run", &SpeedRunEnabled); InlineKeybindChip("##kb_speed", &SpeedRunBind);
                            ImGui::Checkbox("TP Wall", &TpWallEnabled); InlineKeybindChip("##kb_tpwall", &TpWallBind);
                            ImGui::Checkbox("Tela Parada", &TelaParadaEnabled); InlineKeybindChip("##kb_tela", &TelaParadaBind);
                            ImGui::Separator();
                            ImGui::Checkbox("Ghost Lag", &GhostLagEnabled); InlineKeybindChip("##kb_ghost", &GhostLagKey);
                            ImGui::Checkbox("Fake Lag", &FakeLagEnabled); InlineKeybindChip("##kb_fakelag", &FakeLagKey);
                            ImGui::Checkbox("TeleSpot (Sky TP)", &TeleSpotEnabled); InlineKeybindChip("##kb_telespot", &TeleSpotBind);
                        }
                        ImGui::EndChild();

                        ImGui::SameLine(0, 10);

                        ImGui::BeginChild("##c_right", ImVec2(colW, colH), true);
                        {
                            ImGui::TextUnformatted("Speed Run");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##speed_run", &SpeedRunValue, 1.0f, 4.0f, "%.1fx");
                            ImGui::Spacing();
                            ImGui::TextUnformatted("TP Wall Dist");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##tpwall_dist", &TpWallDistance, 0.5f, 5.0f, "%.1f m");
                            ImGui::Spacing();
                            ImGui::TextUnformatted("TeleSpot Height");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##telespot_h", &TeleSpotHeight, 0.0f, 15.0f, "+%.1f m");
                            ImGui::TextUnformatted("TeleSpot Mode");
                            ImGui::SetNextItemWidth(-1);
                            if (TeleSpotMode < 0 || TeleSpotMode > 1) TeleSpotMode = 0;
                            const char* tsModes[] = { "Step + Auto-Soltar", "Instant + Soltar" };
                            ImGui::Combo("##telespot_mode", &TeleSpotMode, tsModes, 2);
                            ImGui::Checkbox("TeleSpot WinDivert", &TeleSpotUseNet);
                            const char* tsStatus = TeleSpotCombo::GetStatus();
                            if (tsStatus && tsStatus[0]) {
                                ImGui::TextColored(ImVec4(0.35f, 0.85f, 1.0f, 1.0f), "%s", tsStatus);
                            }
                            const char* tsDiag = TeleSpotCombo::GetDiagReport();
                            if (tsDiag && tsDiag[0]) {
                                ImGui::TextWrapped("%s", tsDiag);
                            }
                            const char* tsLogPath = TeleSpotCombo::GetLogPath();
                            if (tsLogPath && tsLogPath[0]) {
                                ImGui::TextDisabled("TXT Log: %s", tsLogPath);
                            }
                            ImGui::Spacing();
                            ImGui::TextUnformatted("Ghost Delay");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderInt("##ghost_delay", &GhostLagDelay, 500, 10000, "%d ms");
                            ImGui::TextUnformatted("Fake Delay");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderInt("##fake_delay", &FakeLagDelay, 200, 5000, "%d ms");
                            bool isNetErr = false, isNetOn = false;
                            std::string netSt = NetLagManager::GetStatusSummary(isNetErr, isNetOn);
                            if (!netSt.empty()) {
                                ImVec4 col = isNetErr ? ImVec4(0.95f, 0.35f, 0.35f, 1.0f)
                                           : (isNetOn ? ImVec4(0.3f, 0.9f, 0.4f, 1.0f) : ImVec4(0.75f, 0.8f, 0.85f, 1.0f));
                                ImGui::TextColored(col, "%s", netSt.c_str());
                            }
                        }
                        ImGui::EndChild();
                    }
                    else if (active_tab == 1)
                    {
                        ImGui::BeginChild("##a_left", ImVec2(colW, colH), true);
                        {
                            ImGui::Checkbox("Silent Aim", &AimbotEnabled); InlineKeybindChip("##kb_silent", &SilentAimBind);
                            ImGui::Checkbox("AimKill (360)", &AimKillEnabled); InlineKeybindChip("##kb_aimkill", &AimKillBind);
                            ImGui::Checkbox("Rage Aimbot", &RageAimEnabled); InlineKeybindChip("##kb_rage", &RageAimBind);
                            ImGui::Checkbox("Memory Aim", &MemoryAimEnabled); InlineKeybindChip("##kb_memaim", &MemoryAimBind);
                            ImGui::Separator();
                            ImGui::Checkbox("Draw FOV", &AimbotDrawFov);
                            ImGui::Checkbox("Prediction", &SilentPrediction);
                            ImGui::Checkbox("Visible Only", &SilentVisibleOnly);
                            ImGui::Checkbox("Ignore Knocked", &SilentIgnoreKnocked);
                        }
                        ImGui::EndChild();

                        ImGui::SameLine(0, 10);

                        ImGui::BeginChild("##a_right", ImVec2(colW, colH), true);
                        {
                            ImGui::TextUnformatted("FOV");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##aim_fov", &AimbotFov, 20.0f, 400.0f, "%.0f px");
                            ImGui::Spacing();
                            ImGui::TextUnformatted("Target Hitbox");
                            ImGui::SetNextItemWidth(-1);
                            static const char* aimBones[] = { "Head", "Chest / Spine", "Body / Hip" };
                            ImGui::Combo("##aim_bone", &SilentHitbox, aimBones, IM_ARRAYSIZE(aimBones));
                            ImGui::Spacing();
                            ImGui::TextUnformatted("Memory Smooth");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##mem_smooth", &MemoryAimSmooth, 1.0f, 15.0f, "%.1f");
                            ImGui::Spacing();
                            ImGui::TextUnformatted("Max Aim Distance");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##aim_dist", &AimMaxDistance, 20.0f, 400.0f, "%.0f m");
                            ImGui::Spacing();
                            ImGui::TextUnformatted("AimKill Speed");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderInt("##aimkill_speed", &AimKillSpeed, 1, 10, "%d");
                        }
                        ImGui::EndChild();
                    }
                    else if (active_tab == 2)
                    {
                        ImGui::BeginChild("##v_left", ImVec2(colW, colH), true);
                        {
                            ImGui::Checkbox("ESP Line", &EspLineZ);
                            ImGui::Checkbox("ESP Box", &ESPBox);
                            ImGui::Checkbox("Fill Box", &ESPFillBox);
                            ImGui::Checkbox("Name", &ESPNameZ);
                            ImGui::Checkbox("Skeleton", &ESPBones);
                            ImGui::Checkbox("Health", &ESPHealth);
                            ImGui::Checkbox("Health MAX", &ESPHealthMAX);
                            ImGui::Checkbox("Weapon Icon", &EspWeaponsICON);
                            ImGui::Checkbox("Weapon Text", &EspWeaponsTex);
                            ImGui::Checkbox("Wukong", &ShowInvis);
                            ImGui::Checkbox("Show Team", &ShowTeam);
                            ImGui::Checkbox("iPad View", &IPadViewEnabled);
                        }
                        ImGui::EndChild();

                        ImGui::SameLine(0, 10);

                        ImGui::BeginChild("##v_right", ImVec2(colW, colH), true);
                        {
                            ImGui::TextUnformatted("Box Style");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::Combo("##esp_box_style", &SelectedESPBoxStyle, ESPBoxOptions, IM_ARRAYSIZE(ESPBoxOptions));

                            ImGui::TextUnformatted("iPad View FOV");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##ipad_fov", &IPadViewFov, -20.0f, 60.0f, "%+.0f");

                            ImGui::TextUnformatted("iPad View Dist");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##ipad_back", &IPadViewBack, -3.0f, 5.0f, "%+.1f");

                            ImGui::TextUnformatted("Max Distance");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderInt("##max_dist", &maxDistance, 50, 1000, "%d m");

                            ImGui::TextUnformatted("Line Thickness");
                            ImGui::SetNextItemWidth(-1);
                            ImGui::SliderFloat("##line_thick", &lineThicknessBase, 0.5f, 5.0f, "%.1f");

                            ImGui::Separator();
                            ImGui::ColorEdit4("Box", (float*)&boxColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImGui::ColorEdit4("Fill Box", (float*)&fillBoxColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImGui::ColorEdit4("Name", (float*)&namecolor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImGui::ColorEdit4("Skeleton", (float*)&bonesColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImGui::ColorEdit4("Health", (float*)&healthColor, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImVec4 invVec = ImGui::ColorConvertU32ToFloat4(invisibleColor);
                            if (ImGui::ColorEdit4("Wukong", (float*)&invVec, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar)) {
                                invisibleColor = ImGui::ColorConvertFloat4ToU32(invVec);
                            }
                        }
                        ImGui::EndChild();
                    }
                    else if (active_tab == 6)
                    {
                        ImGui::BeginChild("##s_left", ImVec2(colW, colH), true);
                        {
                            ImGui::ColorEdit4("Accent", (float*)&color_edit4, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaBar);
                            ImGui::Spacing();
                            ImGui::TextDisabled("[INS] Toggle Menu");
                            ImGui::TextDisabled("[DEL] Panic / Exit");
                        }
                        ImGui::EndChild();

                        ImGui::SameLine(0, 10);

                        ImGui::BeginChild("##s_right", ImVec2(colW, colH), true);
                        {
                            ImGui::TextDisabled("FPS: %.0f", ImGui::GetIO().Framerate);
                            ImGui::Spacing();
                            if (ImGui::Button("Close Overlay", ImVec2(-1, 26))) {
                                EnabledEsp = false;
                                done = true;
                                ::PostQuitMessage(0);
                            }
                        }
                        ImGui::EndChild();
                    }
                }
                ImGui::End();
                ImGui::PopStyleColor(8);
                ImGui::PopStyleVar(6);
            }

           
        }


        

        // Rendering
        ImGui::Render();
        const float clear_color_with_alpha[4] = { 0.f, 0.f, 0.f, 0.f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        // Present
        HRESULT hr = g_pSwapChain->Present(1, 0);   // Present with vsync
        //HRESULT hr = g_pSwapChain->Present(0, 0); // Present without vsync
        g_SwapChainOccluded = (hr == DXGI_STATUS_OCCLUDED);
    }

    // Cleanup
    SilentAimEngine::Stop();
    NetLagManager::StopAll();
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

//llamarlo como dll o exe

bool IsProcessAdmin()
{
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(
        &NtAuthority,
        2,
        SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS,
        0, 0, 0, 0, 0, 0,
        &adminGroup))
    {
        CheckTokenMembership(NULL, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }

    return isAdmin == TRUE;
}

#ifdef _WIN64 
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
    {
        DisableThreadLibraryCalls(hinstDLL);


        if (!IsProcessAdmin())
        {
            MessageBoxA(
                NULL,
                "ERROR:\n\nEl emulador NO se esta ejecutando como ADMINISTRADOR.\n\n"
                "Cierra el emulador y vuelvelo a ejecutar como administrador.", "",
                MB_ICONERROR | MB_OK
            );

            // ❌ Cancela la carga de la DLL
            return FALSE;
        }


        hThread1 = (HANDLE)_beginthreadex(
            nullptr,
            0,
            (_beginthreadex_proc_type)maindll,
            nullptr,
            0,
            nullptr
        );



        if (!hThread1)
            return FALSE;

        break;
    }

    case DLL_PROCESS_DETACH:
    {
        if (hCurrentUIThread) {
            WaitForSingleObject(hCurrentUIThread, INFINITE);
            CloseHandle(hCurrentUIThread);
        }

        if (hThread1) {
            WaitForSingleObject(hThread1, INFINITE);
            CloseHandle(hThread1);
        }

        break;
    }
    }
    return TRUE;
}
#endif


int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    maindll();
    return 0;
}


// Helper functions



bool CreateDeviceD3D(HWND hWnd)
{
    // Setup swap chain
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; // <-- cambiado
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

    HRESULT res = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED)
        res = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_WARP, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK)
        return false;

    // Transparencia DWM
    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(hWnd, &margins);

    DWM_BLURBEHIND bb = { 0 };
    bb.dwFlags = DWM_BB_ENABLE;
    bb.fEnable = TRUE;
    bb.hRgnBlur = NULL;
    DwmEnableBlurBehindWindow(hWnd, &bb);

    CreateRenderTarget();
    return true;
}


void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = NULL; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = NULL; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer = nullptr;
    if (SUCCEEDED(g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer))) && pBackBuffer)
    {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = NULL; }
}

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Win32 message handler
// You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
// - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
// - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
// Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_ResizeWidth = (UINT)LOWORD(lParam); // Queue resize
        g_ResizeHeight = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}
