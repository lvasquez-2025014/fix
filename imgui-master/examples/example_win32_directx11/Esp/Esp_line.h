#include "vector.h"
#include "adb.h"

#include <array>
#include <cstdarg>
#include <deque>
#include <imgui_internal.h>
#define WINDIVERTEXPORT extern
#include "../win64/windivert.h"
#undef WINDIVERTEXPORT


double getCurrentTime() {
    auto now = std::chrono::high_resolution_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now).count() / 1000.0;
}

namespace font {
    inline ImFont* fuentezada = nullptr;
    inline ImFont* oñod = nullptr;

}

inline ImFont* medium_font[30];
char defaultName[255] = "";
inline ImColor lineaverdexdddd(0, 255, 0);

ImVec4 hongoColor(0.0f, 0.0f, 1.0f, 1.0f);
ImVec4 fillBoxColor = ImVec4(0.0f, 0.0f, 1.0f, 1.0f);
ImVec4 namecolor(1.0f, 0.823f, 0.0f, 1.0f);
ImVec4 lineColorEnemy(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 lineColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImU32 invisibleColor = IM_COL32(160, 32, 240, 200);
ImVec4 BoxColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 healthColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 WeaponsColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 Weaponstext = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 bonesColor = ImVec4(255, 182, 193, 255);
ImVec4 bonesColorCIRCULOS = ImVec4(0, 128, 255, 255);
ImVec4 fovColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 crosshairColor = ImVec4(0.0f, 0.0f, 1.0f, 1.0f);
ImVec4 userColorAmarillo = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
inline ImVec4 ColorFov = ImColor(255, 255, 255);
ImVec4 boxColor(1.0f, 1.0f, 1.0f, 1.0f);
ImVec4 lineColorTeam(0.0f, 1.0f, 0.0f, 1.0f);

const char* cheat_name = " ";
std::string EspADB = "/ostorga";
int g_windowWidth = GetSystemMetrics(SM_CXSCREEN);
int g_windowHeight = GetSystemMetrics(SM_CYSCREEN);
HWND hdPlayerWindow;
static auto clickStartTime = std::chrono::steady_clock::time_point();
bool PullPlayer = false;

inline namespace Main {
    bool EspMode;
    bool EnabledEsp = false;
}

int RadioMagnet = 200.0f;
std::chrono::steady_clock::time_point lastFireTime;
const int fireCooldownMs360 = 100; // Ajusta este valor según necesites
float PullDis = 300.0f; // Distancia máxima para pull
float PullFov = 300.0f; // FOV para el pull
float pullTime = 0.0f;
float suavidad360 = 2.0f; // Factor de suavidad

int VidaType = 0;
const char* items5[] = { "Right", "Left", "Below" };

inline namespace Combox {
    static int bypass_combo = 1;
    const char* bypass_list[] = { "Normal", "Max", "x86" };
}

int TpSelection = 0;
const char* listTp[] = { "Neck", "Head", "Chest" };

int SelectedPullBone = 0;
const char* PullBoneOptions[] = { "Head", "Neck" ,"Root" };
//fasat
 bool FastFire = false;
bool EnemyPullEnabledHead = false;
bool PuntoESP = false;
bool caidarapida = false;
bool enemyTeleport = false;
float enemydistancechupa = 0.0f;
float enemyplayerdistance = 5.0f;
float enemysidechupa = 0.0f;
bool ESPinfoZada = true;
bool ESPinfoZada2 = true;
bool ScopeOffset = false;
bool ESPFillBox = true;
bool ESPHongo = true;

static float screenPullRangesilent = 140.0f;
static float PullHeightOffset = -0.05f;
static float screenPullRange = 220.0f;
static float minDistanceToSkip = 0.5f;
static float smoothFactorFull = 0.15f;
static float fire_interval_value = 0.3f;

struct PlayerData {
    uint32_t entity;
    std::string name;
    float distance;
};
std::vector<PlayerData> detectedPlayers;


bool EspEnabled = true;
bool EspBox = false, ESPBones = false, EspLineZ = false, ESPNameZ = false;
bool ShowFov = false, Shadow = false, rainbowMode = false, rgbMode = false;
static bool ShowTeam = false, ShowInvis = false, ShowWukongOrion = false;

bool AimbotRotation, AimbotRage, AimbotRage2, AimbotPlayerX, AimPrediction;
bool SilentHook, SilentHookG, aimbotHEX, alreadyReplaced = false;
bool AimbotEnabled = false;
bool RageAimEnabled = false;
bool MemoryAimEnabled = false;
int SilentHitbox = 0;            // 0 = Head, 1 = Chest/Spine, 2 = Body/Hip
bool SilentPrediction = true;
bool SilentIgnoreKnocked = true;
bool SilentVisibleOnly = true;
bool AimbotDrawFov = true;
float AimbotFov = 120.0f;
float MemoryAimSmooth = 1.0f;
float AimMaxDistance = 200.0f;
bool NoRecoil = false, InstantFire = false, quickswitch = false, bugmira = false;
bool noreloadpro = false, MedkitHack = false, DamageFake = false, DamageFake2 = false, BugCamara = false, QuickSniper = false;
bool InfiniteBullents = false, MedikitFast = false, VisionHack = false;
bool IPadViewEnabled = false;
float IPadViewFov = 18.0f;
float IPadViewBack = 0.0f;
bool CooldownReduction = false;
bool SpeedRunEnabled = false;
float SpeedRunValue = 1.5f;
bool TpWallEnabled = false;
float TpWallDistance = 1.5f;
float TpWallSmooth = 5.0f;
bool TelaParadaEnabled = false;
int TpWallBind = 0;
int SilentAimBind = 0;
int RageAimBind = 0;
int MemoryAimBind = 0;
int SpeedRunBind = 0;
int TelaParadaBind = 0;
bool GhostLagEnabled = false;
int GhostLagKey = 0;
int GhostLagDelay = 5000;
bool FakeLagEnabled = false;
int FakeLagKey = 0;
int FakeLagDelay = 2000;
bool TeleSpotEnabled = false;
int TeleSpotBind = 0;
float TeleSpotHeight = 3.0f;
int TeleSpotMode = 2; // Step + Auto-Soltar
bool TeleSpotUseNet = false;
bool TeleSpotPinUnfreeze = false;

bool PlayerZ = false, TpBaseCheck = false, UnderPlayerrr = false, FastFall = false;
bool TeleportBase = false, bTeleportEnabled = false, TpEnemyCheck = false;
bool NightMode = false, WallHackOffset = false;
bool TeleKCheck = false, TeleportMarkk = false, IgnoreAlture = true;
bool FlyWall = false, Rapidfall = false, isFrozen = false;
bool ESPinfo = false, ESPBox = false, ESPCercania = false, glowMode = true;
bool Bugmira = false, IsTeam = false, ESPID = false, ESPDisctanc = false;
bool mirabonita = false;
bool EspWeaponsICON = false, EspWeaponsTex = false, EspText = false;
bool UpCheck = false;
bool ESPHealth = false;
bool ESPHealthMAX = false;
bool isVisible = false, isDead = false, isKnocked = false, isCurrentlyFiring = false;
bool isFiring = false, QuickSwitchActive = false, BugCamaraActive = false;
///////
bool  AimSafeOn = false;
float AimSafeFov = 80.0f;
float AimSafeSmooth = 3.0f;
float AimSafeSens = 1.0f;
float AimSafeMaxDist = 150.0f;
bool  AimSafeVisibleOnly = true;
static int aimbot_combo;
const char* aimbot_list[] = { "Head", "Neck", "Leggit" };

static int rotation_combo;
const char* rotation_list[] = { "Head", "Neck", "Chest" };

static int silent_combo;
const char* silent_list[] = { "Normal", "360", "Fov Ultra" };

int SelectedESPBoxStyle = 1;
const char* ESPBoxOptions[4] = { "None", "Normal", "Filled", "Corners" };

int SelectedTeleport = 0;
bool SpringHack = false;


float lineThicknessBase = 0.8f;
float NightIntensity = 0.7f;
static float velocidadcaida = 0.2f;
static float valueFire = 0.75f;
static float valuexde = 10.0f;
static float velocidadmedikit = 0.75f;

int maxDistance = 500;
int FovAll = 150;
int DistanceAll = 500;
int VisionSlider = 30;
int SecondsLag = 1;
int InfinitySliders = 555;
int TpDistance = 180;


int FovRage = 180;
int DistanceRage = 150;
int delayToHeadMs = 200;
int DelayHead = 300;


int FovRotation = 360;
int DistanceRotation = 150;
int FovHook = 360;
int DistanceHook = 150;


int EnemyDistance = 0;
int EnemyDistanceX = 8;
int EnemySide = 0;
int UpX = 5;


#ifndef BOOL3_H
#define BOOL3_H

enum class Bool3 {
    True,
    False,
    Unknown
};

#endif

// ClipGuard para manejar el recorte en ImGui
struct ClipGuard {
    ImDrawList* a; ImDrawList* b;
    ClipGuard(ImDrawList* a_, ImDrawList* b_, ImVec2 mn, ImVec2 mx) : a(a_), b(b_) {
        if (a) a->PushClipRect(mn, mx, true);
        if (b) b->PushClipRect(mn, mx, true);
    }
    ~ClipGuard() {
        if (b) b->PopClipRect();
        if (a) a->PopClipRect();
    }
};

// Dibuja un polígono con efecto de resplandor (glow) alrededor
static inline void PolyGlow(ImDrawList* dl, const ImVec2* pts, int count, ImU32 color, float strength = 6.0f, int layers = 6) {
    if (!dl || !pts || count <= 1 || layers <= 0 || strength <= 0.0f) return;
    for (int i = 1; i <= layers; ++i) {
        float t = (float)i / (float)layers;
        int a = (int)(255.0f * (0.10f * (1.0f - t)));
        ImU32 c = (color & 0x00FFFFFFu) | ((ImU32)a << 24);
        dl->AddPolyline(pts, count, c, ImDrawFlags_Closed, 1.0f + t * (strength * 0.15f));
    }
}

// Dibuja un rectángulo con efecto de resplandor (glow) alrededor
static inline void DrawGlowRect(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 color, float strength = 12.0f, int layers = 8, float rounding = 0.0f)
{
    if (!dl) return;
    if (!(std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(b.x) && std::isfinite(b.y))) return;
    if (a.x >= b.x || a.y >= b.y || strength <= 0.0f || layers <= 0) return;

    // preserva el alpha de 'color'
    const int base_a = (int)((color >> IM_COL32_A_SHIFT) & 0xFF);

    for (int i = 1; i <= layers; ++i) {
        const float t = (float)i / (float)layers;
        const float inflate = t * strength;
        // desvanecido y respetar alpha base
        int alpha = (int)(base_a * (0.10f * (1.0f - t)));
        ImU32 c = (color & 0x00FFFFFFu) | ((ImU32)alpha << IM_COL32_A_SHIFT);

        // grosor 1.0f, flags modernos (no usar corner-flags legacy)
        dl->AddRect(ImVec2(a.x - inflate, a.y - inflate),
            ImVec2(b.x + inflate, b.y + inflate),
            c,
            rounding,                 // puedes hacer rounding + inflate*0.3f si quieres que crezca
            ImDrawFlags_None,
            1.0f);
    }
}

// Font ESPWeapon
namespace font
{
    inline ImFont* WeaponsIco = nullptr;
}




// Leer cadena wide (UTF-16) desde memoria del juego
std::wstring ReadWideString(uintptr_t nameAddr, size_t maxLength = 64) {
    std::wstring result;

    for (size_t i = 0; i < maxLength; i++) {
        uint16_t wchar_value = 0;
        if (!ReadZ(nameAddr + 0xC + (i * 2), wchar_value)) {
            break;
        }
        if (wchar_value == 0x0000) {
            break;
        }

        result += static_cast<wchar_t>(wchar_value);
    }

    return result;
}

// Convertir UTF-16 (std::wstring) a UTF-8 (std::string)
std::string ConvertUTF16ToUTF8(const std::wstring& wstr) {
    if (wstr.empty()) return "";

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size_needed <= 0) return "[InvalidName]";

    std::string utf8Str(size_needed - 1, 0);
    if (!WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &utf8Str[0], size_needed, nullptr, nullptr)) {
        return "[InvalidName]";
    }

    return utf8Str;
}

// Convertir cadena ANSI a UTF-8
std::string ANSItoUTF8(const std::string& ansiStr) {
    int wideLen = MultiByteToWideChar(CP_ACP, 0, ansiStr.c_str(), -1, nullptr, 0);
    std::wstring wideStr(wideLen, 0);
    MultiByteToWideChar(CP_ACP, 0, ansiStr.c_str(), -1, &wideStr[0], wideLen);

    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string utf8Str(utf8Len, 0);
    WideCharToMultiByte(CP_UTF8, 0, wideStr.c_str(), -1, &utf8Str[0], utf8Len, nullptr, nullptr);

    return utf8Str;
}

static Vector3 Normalize(const Vector3& v)
{
    float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (length == 0) return Vector3{ 0,0,0 };
    return Vector3{ v.x / length, v.y / length, v.z / length };
}

// Leer nombre del jugador desde memoria y convertirlo a UTF-8
std::string ReadPlayerName(uintptr_t nameAddr) {
    return ConvertUTF16ToUTF8(ReadWideString(nameAddr));
}

// Obtener ID del arma equipada
uint32_t zGetInfoW(uint32_t player, bool zWOnScan = true)
{
    uint32_t zWdata, zWdata1, zWdata2, zWID;
    if (zWOnScan)
    {
        if (!ReadZ(player + 0x44, zWdata)) return 0;
        if (!ReadZ(zWdata + 0x8, zWdata1)) return 0;
        if (!ReadZ(zWdata1 + 0x20, zWdata2)) return 0;
        if (ReadZ(zWdata2 + 0x10, zWID)) return zWID;
    }
    return 0;
}

static bool s_weapons[7] = { false, false, false, false, false, false ,false, };
static const char* i_weapons[7] = { "AWM", "KAR98K", "M828", "AWM-Y", "M24", "KORD", "VSK94", };

const char* AimKeyNames[] = {
    "Left Mouse",
    "Right Mouse",
    "Middle Mouse",
    "Shift",
    "Control",
    "Alt"
};

// =========== Esp Armas Nombres ===========
const char* zGetWName(uint32_t ID)
{
    switch (ID)
    {
    case 0:       return "AK47";
    case 1:       return "Punos";
    case 2:       return "M4A1";
    case 3:       return "USP";
    case 4:       return "AWM";
    case 5:       return "M1014";
    case 6:       return "AK47";
    case 7:       return "UMP";
    case 8:       return "MP5";
    case 9:       return "DESERT EAGLE";
    case 10:      return "G18";
    case 11:      return "M14";
    case 12:      return "SCAR";
    case 13:      return "VSS";
    case 14:      return "GROZA";
    case 15:      return "MP40";
    case 16:      return "SARTEN";
    case 17:      return "MACHETE";
    case 18:      return "SKS";
    case 19:      return "M249";
    case 20:      return "M1873";
    case 21:      return "KAR98K";
    case 24:      return "FAMAS";
    case 25:      return "M500";
    case 26:      return "SVD";
    case 27:      return "BATE";
    case 28:      return "XM8";
    case 29:      return "SPAS12";
    case 30:      return "M60";
    case 32:      return "P90";
    case 33:      return "AN94";
    case 34:      return "KATANA";
    case 35:      return "CG15";
    case 39:      return "PLASMA";
    case 41:      return "M1887";
    case 43:      return "THOMPSON";
    case 45:      return "M828";
    case 46:      return "AUG";
    case 47:      return "PARAFAL";
    case 48:      return "WOODPECKER";
    case 49:      return "VECTOR";
    case 50:      return "MAG-7";
    case 51:      return "HOZ";
    case 54:      return "KORD";
    case 55:      return "M1917";
    case 56:      return "USP-2";
    case 57:      return "KINGFISHER";
    case 58:      return "MINI UZI";
    case 60:      return "MP5 1";
    case 62:      return "VSS 1";
    case 65:      return "AWM-Y";
    case 67:      return "FAMAS 1";
    case 70:      return "GROZA-X";
    case 71:      return "M249-X";
    case 72:      return "SVD-Y";
    case 73:      return "G36";
    case 75:      return "M24";
    case 78:      return "RIFLE CURATIVO";
    case 80:      return "M4A1 1";
    case 81:      return "M4A1 2";
    case 82:      return "M4A1 3";
    case 86:      return "CHARGE BUSTER";
    case 88:      return "MAC10";
    case 89:      return "AC80";
    case 93:      return "PISTOLA CURATIVA";
    case 99:      return "ARMA ESCUDO";
    case 100:     return "LANZALLAMAS";
    case 119:     return "M1887-X";
    case 120:     return "MP5 2";
    case 121:     return "MP5 3";
    case 124:     return "VSS 2";
    case 125:     return "VSS 3";
    case 130:     return "FAMAS 2";
    case 131:     return "FAMAS 3";
    case 150:     return "BIZON";
    case 178:     return "SCAR 1";
    case 179:     return "SCAR 2";
    case 180:     return "SCAR 3";
    case 181:     return "TROGON";
    case 182:     return "TROGON - GRANADA";
    case 184:     return "M1014 1";
    case 185:     return "M1014 2";
    case 186:     return "M1014 3";
    case 193:     return "AUG 1";
    case 194:     return "AUG 2";
    case 195:     return "AUG 3";
    case 197:     return "VSK94";
    case 228:     return "MAC10 1";
    case 229:     return "MAC10 2";
    case 230:     return "MAC10 3";
    case 602:     return "GRANADA CEGADORA";
    case 608:     return "GRANADA HIELO";
    case 1204:    return "PARED GLOO";
    case 10449:   return "TRIPLE SHURIKEN";
    case 21001:   return "PISTOLA CURATIVA-Y";
    case 21002:   return "M590";
    case 21003:   return "HEAVY SHURIKEN";
    case 21004:   return "LIGHT SHURIKEN";
    default:      return "Desconocido";
    }
}
const char* zGetWIcon(uint32_t ID) {
    switch (ID) {
    case 0:   return "K";
    case 1: return "h";
    case 2: return "b";
    case 3: return "+";
    case 4: return "L";
    case 5: return "j";
    case 6: return "K";
    case 7: return "3";
    case 8:   return "f";
    case 9:   return "9";
    case 10:   return "A";
    case 11:   return "&";
    case 12:   return "-";
    case 13:   return "5";
    case 14:   return "P";
    case 15:   return "W";
    case 16:   return ".";
    case 17:   return ":";
    case 18:   return "U";
    case 19:   return "M";
    case 20:   return "=";
    case 21:   return "i";
    case 24:   return "E";
    case 25:   return "B";
    case 26:   return "[";
    case 27:   return "F";
    case 28:   return "`";
    case 29:   return ")";
    case 30:   return "'";
    case 32:   return "4";
    case 33:   return "/";
    case 34:   return ">";
    case 35:   return "]";
    case 39:   return "R";
    case 41:   return "S";
    case 43:   return "<";
    case 45:   return "#";
    case 46:   return "e";
    case 47:   return "I";
    case 48:   return "C";
    case 49:   return "N";
    case 50:   return "Q";
    case 51:   return "V";
    case 54:   return ";";
    case 55:   return "c";
    case 56:   return "+";
    case 57:   return ",";
    case 58:   return "O";
    case 60: return "f";
    case 62: return "5";
    case 65: return "L";
    case 67:   return "E";
    case 70:   return "P";
    case 72:   return "[";
    case 71:   return "M";
    case 73:   return "D";
    case 75:   return "8";
    case 78:   return "(";
    case 80:   return "b";
    case 81:   return "b";
    case 82:   return "b";
    case 86:   return "T";
    case 88:   return "%";
    case 89:   return "G";
    case 93:   return "_";
    case 99:   return "$";
    case 100:   return "Y";
    case 119:   return "S";
    case 120: return "f";
    case 121: return "f";
    case 124: return "5";
    case 125: return "5";
    case 130:   return "E";
    case 131:   return "E";
    case 150:   return "a";
    case 178:   return "-";
    case 179:   return "-";
    case 180:   return "-";
    case 181:   return "*";
    case 182:   return "*";
    case 184:   return "j";
    case 185:   return "j";
    case 186:   return "j";
    case 193:   return "e";
    case 194:   return "e";
    case 195:   return "e";
    case 197:   return "Z";
    case 228:   return "%";
    case 229:   return "%";
    case 230:   return "%";
    case 602:   return "1";
    case 608:   return "1";
    case 1204:   return "g";
    case 10449:   return "m";
    case 21001:   return "_";
    case 21002:   return "?";
    case 21003:   return "k";
    case 21004:   return "l";
    default: return "n";
    }
}

void zRenderWeapon(const ImFont* zFont, ImVec2 Pos, ImColor Color, bool borde, float size, const char* zIDW)
{
    auto DrawList = ImGui::GetForegroundDrawList();
    if (borde)
    {
        ImU32 black = IM_COL32(0, 0, 0, 255);
        DrawList->AddText((ImFont*)zFont, size, ImVec2(Pos.x - 1, Pos.y - 1), black, zIDW, nullptr);
        DrawList->AddText((ImFont*)zFont, size, ImVec2(Pos.x + 1, Pos.y - 1), black, zIDW, nullptr);
        DrawList->AddText((ImFont*)zFont, size, ImVec2(Pos.x - 1, Pos.y + 1), black, zIDW, nullptr);
        DrawList->AddText((ImFont*)zFont, size, ImVec2(Pos.x + 1, Pos.y + 1), black, zIDW, nullptr);
    }
    DrawList->AddText((ImFont*)zFont, size, Pos, (ImU32)Color, zIDW, nullptr);
}

bool IsWeaponSelected(uint32_t weaponId)
{
    if (weaponId == 0) return false;

    switch (weaponId)
    {
    case 4:   return s_weapons[0]; // AWM
    case 21:  return s_weapons[1]; // KAR98K
    case 45:  return s_weapons[2]; // M828
    case 65:  return s_weapons[3]; // AWM-Y
    case 75:  return s_weapons[4]; // M24
    case 54:  return s_weapons[5]; // KORD
    case 197: return s_weapons[6]; // VSK94
    default:  return false;
    }
}

// Esp Team
Bool3 IsTeamVar = Bool3::Unknown;
uint32_t currentPullTarget = 0;
std::unordered_map<uint32_t, Vector3> originalPositions; // Corregí el nombre "originalPositons"

namespace NetLagManager {
    static const char* kGhostFilter = "outbound and udp and udp.DstPort >= 10000 and udp.DstPort <= 20000 and udp.PayloadLength >= 48";
    static const char* kFakeFilter  = "(inbound or outbound) and udp and ((udp.SrcPort >= 10000 and udp.SrcPort <= 20000) or (udp.DstPort >= 10000 and udp.DstPort <= 20000)) and udp.PayloadLength >= 48";

    using PFN_WinDivertOpen     = decltype(&WinDivertOpen);
    using PFN_WinDivertRecv     = decltype(&WinDivertRecv);
    using PFN_WinDivertSend     = decltype(&WinDivertSend);
    using PFN_WinDivertClose    = decltype(&WinDivertClose);
    using PFN_WinDivertShutdown = decltype(&WinDivertShutdown);
    using PFN_WinDivertSetParam = decltype(&WinDivertSetParam);

    struct WinDivertApi {
        PFN_WinDivertOpen     Open     = nullptr;
        PFN_WinDivertRecv     Recv     = nullptr;
        PFN_WinDivertSend     Send     = nullptr;
        PFN_WinDivertClose    Close    = nullptr;
        PFN_WinDivertShutdown Shutdown = nullptr;
        PFN_WinDivertSetParam SetParam = nullptr;
    };

    static WinDivertApi      g_api;
    static HMODULE           g_dll = nullptr;
    static std::wstring      g_dllDir;
    static std::atomic<bool> g_apiLoaded{ false };
    static std::mutex        g_apiMutex;
    static int               s_moduleAnchor = 0;

    static std::wstring DirName(const std::wstring& file) {
        size_t pos = file.find_last_of(L"\\/");
        if (pos == std::wstring::npos) return std::wstring();
        return file.substr(0, pos);
    }

    static std::wstring ModuleDir() {
        HMODULE mod = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                reinterpret_cast<LPCWSTR>(&s_moduleAnchor), &mod) || !mod)
            return std::wstring();
        wchar_t path[MAX_PATH] = {};
        if (!GetModuleFileNameW(mod, path, MAX_PATH)) return std::wstring();
        return DirName(path);
    }

    static std::wstring ExeDir() {
        wchar_t path[MAX_PATH] = {};
        if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return std::wstring();
        return DirName(path);
    }

    static std::wstring CurrentDir() {
        wchar_t path[MAX_PATH] = {};
        if (!GetCurrentDirectoryW(MAX_PATH, path)) return std::wstring();
        return path;
    }

    static bool FileExistsW(const std::wstring& path) {
        if (path.empty()) return false;
        DWORD attr = GetFileAttributesW(path.c_str());
        return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
    }

    static const wchar_t* DriverFileName() {
        return (sizeof(void*) == 8) ? L"WinDivert64.sys" : L"WinDivert32.sys";
    }

    static std::wstring FindDriverFile() {
        const std::wstring dirs[] = { g_dllDir, ModuleDir(), ExeDir(), CurrentDir() };
        for (const auto& d : dirs) {
            if (d.empty()) continue;
            std::wstring candidate = d + L"\\" + DriverFileName();
            if (FileExistsW(candidate)) return candidate;
        }
        return std::wstring();
    }

    static void PrepareDriverFile(std::string& msg) {
        std::wstring source = FindDriverFile();
        if (source.empty()) {
            msg = "WinDivert64.sys not found";
            return;
        }
        std::wstring exeDir = ExeDir();
        if (exeDir.empty()) return;
        std::wstring dest = exeDir + L"\\" + DriverFileName();
        if (_wcsicmp(source.c_str(), dest.c_str()) != 0 && !FileExistsW(dest)) {
            CopyFileW(source.c_str(), dest.c_str(), TRUE);
        }
    }

    static bool LoadApi(std::string& msg) {
        if (g_apiLoaded.load()) return true;
        std::lock_guard<std::mutex> guard(g_apiMutex);
        if (g_apiLoaded.load()) return true;

        const std::wstring dirs[] = { ModuleDir(), ExeDir(), CurrentDir() };
        HMODULE mod = nullptr;
        std::wstring usedPath;
        for (const auto& d : dirs) {
            if (d.empty()) continue;
            std::wstring dll = d + L"\\WinDivert.dll";
            if (!FileExistsW(dll)) continue;
            mod = LoadLibraryW(dll.c_str());
            if (mod) { usedPath = dll; break; }
        }
        if (!mod) {
            mod = LoadLibraryW(L"WinDivert.dll");
            if (mod) usedPath = L"WinDivert.dll";
        }
        if (!mod) {
            msg = "WinDivert.dll not found";
            return false;
        }

        WinDivertApi api;
        api.Open     = reinterpret_cast<PFN_WinDivertOpen>(GetProcAddress(mod, "WinDivertOpen"));
        api.Recv     = reinterpret_cast<PFN_WinDivertRecv>(GetProcAddress(mod, "WinDivertRecv"));
        api.Send     = reinterpret_cast<PFN_WinDivertSend>(GetProcAddress(mod, "WinDivertSend"));
        api.Close    = reinterpret_cast<PFN_WinDivertClose>(GetProcAddress(mod, "WinDivertClose"));
        api.Shutdown = reinterpret_cast<PFN_WinDivertShutdown>(GetProcAddress(mod, "WinDivertShutdown"));
        api.SetParam = reinterpret_cast<PFN_WinDivertSetParam>(GetProcAddress(mod, "WinDivertSetParam"));

        if (!api.Open || !api.Recv || !api.Send || !api.Close) {
            FreeLibrary(mod);
            msg = "WinDivert.dll missing exports";
            return false;
        }

        g_dllDir    = DirName(usedPath);
        g_api       = api;
        g_dll       = mod;
        g_apiLoaded = true;
        PrepareDriverFile(msg);
        return true;
    }

    static bool EnsureDriver(std::string& msg) {
        std::wstring sys = FindDriverFile();
        if (sys.empty()) {
            msg = "WinDivert64.sys not found";
            return false;
        }
        std::string ignored;
        PrepareDriverFile(ignored);

        SC_HANDLE manager = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT | SC_MANAGER_CREATE_SERVICE);
        if (!manager) {
            msg = "WinDivert OpenSCManager err " + std::to_string(GetLastError());
            return false;
        }

        bool started = false;
        const wchar_t* kSvc = g_api.Shutdown ? L"WinDivert" : L"WinDivert1.3";
        SC_HANDLE svc = OpenServiceW(manager, kSvc, SERVICE_START | SERVICE_QUERY_STATUS | SERVICE_CHANGE_CONFIG);
        if (svc) {
            ChangeServiceConfigW(svc, SERVICE_KERNEL_DRIVER, SERVICE_DEMAND_START,
                                 SERVICE_ERROR_IGNORE, sys.c_str(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
            started = StartServiceW(svc, 0, nullptr) || (GetLastError() == ERROR_SERVICE_ALREADY_RUNNING);
            if (!started) msg = "WinDivert driver err " + std::to_string(GetLastError());
            CloseServiceHandle(svc);
        } else if (GetLastError() == ERROR_SERVICE_DOES_NOT_EXIST) {
            svc = CreateServiceW(manager, kSvc, kSvc, SERVICE_ALL_ACCESS, SERVICE_KERNEL_DRIVER, SERVICE_DEMAND_START,
                                 SERVICE_ERROR_IGNORE, sys.c_str(), nullptr, nullptr, nullptr, nullptr, nullptr);
            if (svc) {
                started = StartServiceW(svc, 0, nullptr) || (GetLastError() == ERROR_SERVICE_ALREADY_RUNNING);
                if (!started) msg = "WinDivert start err " + std::to_string(GetLastError());
                CloseServiceHandle(svc);
            } else {
                msg = "WinDivert CreateSvc err " + std::to_string(GetLastError());
            }
        } else {
            msg = "WinDivert OpenSvc err " + std::to_string(GetLastError());
        }
        CloseServiceHandle(manager);
        return started;
    }

    static void TuneQueue(HANDLE h) {
        if (!h || !g_api.SetParam) return;
        const UINT64 lens[] = { 16384, 8192, 4096 };
        for (UINT64 qLen : lens) {
            if (g_api.SetParam(h, WINDIVERT_PARAM_QUEUE_LENGTH, qLen)) break;
        }
        const UINT64 times[] = { 16000, 8000, 4000, 2000 };
        for (UINT64 qTime : times) {
            if (g_api.SetParam(h, WINDIVERT_PARAM_QUEUE_TIME, qTime)) break;
        }
    }

    struct DelayChannel {
        std::atomic<bool> running{ false };
        std::thread worker;
        std::atomic<HANDLE> handle{ nullptr };
        std::atomic<DWORD> lastError{ 0 };
        std::atomic<uint32_t> queuedCount{ 0 };
    };
    static DelayChannel s_ghostDelay;
    static DelayChannel s_fakeDelay;

    static void WakeRecv(HANDLE h) {
        if (!h || h == INVALID_HANDLE_VALUE) return;
        if (g_api.Shutdown) g_api.Shutdown(h, WINDIVERT_SHUTDOWN_RECV);
        else CancelIoEx(h, nullptr);
    }

    static void DelayWorker(DelayChannel& ch, bool isGhost) {
        auto lastDriverTry = std::chrono::steady_clock::time_point{};
        std::vector<uint8_t> pkt(0x10000);
        while (ch.running.load(std::memory_order_relaxed)) {
            bool active = isGhost ? GhostLagEnabled : FakeLagEnabled;
            if (!active) {
                ch.queuedCount.store(0, std::memory_order_relaxed);
                HANDLE old = ch.handle.exchange(nullptr);
                if (old) g_api.Close(old);
                Sleep(25);
                continue;
            }
            if (!g_apiLoaded.load()) {
                std::string msg;
                if (!LoadApi(msg)) { Sleep(350); continue; }
            }

            HANDLE h = nullptr;
            {
                std::lock_guard<std::mutex> guard(g_apiMutex);
                h = g_api.Open(isGhost ? kGhostFilter : kFakeFilter, WINDIVERT_LAYER_NETWORK, 0, 0);
                if (!h || h == INVALID_HANDLE_VALUE) {
                    ch.lastError.store(GetLastError());
                    auto now = std::chrono::steady_clock::now();
                    if (now - lastDriverTry > std::chrono::seconds(5)) {
                        lastDriverTry = now;
                        std::string ignored;
                        EnsureDriver(ignored);
                    }
                    Sleep(400);
                    continue;
                }
            }
            ch.lastError.store(0);
            TuneQueue(h);
            ch.handle.store(h);

            while (ch.running.load(std::memory_order_relaxed) && (isGhost ? GhostLagEnabled : FakeLagEnabled)) {
                UINT recvLen = 0;
                WINDIVERT_ADDRESS addr{};
                if (!g_api.Recv(h, pkt.data(), (UINT)pkt.size(), &recvLen, &addr) || recvLen == 0) {
                    DWORD err = GetLastError();
                    if (err == ERROR_OPERATION_ABORTED || err == ERROR_INVALID_HANDLE || err == ERROR_BROKEN_PIPE) break;
                    continue;
                }
                int delayMs = isGhost ? GhostLagDelay : FakeLagDelay;
                if (delayMs > 0 && (isGhost ? GhostLagEnabled : FakeLagEnabled)) {
                    ch.queuedCount.store(1, std::memory_order_relaxed);
                    ULONGLONG start = GetTickCount64();
                    while (ch.running.load(std::memory_order_relaxed) &&
                           (isGhost ? GhostLagEnabled : FakeLagEnabled) &&
                           (GetTickCount64() - start < (ULONGLONG)delayMs)) {
                        Sleep(10);
                    }
                    ch.queuedCount.store(0, std::memory_order_relaxed);
                }
                UINT sent = 0;
                g_api.Send(h, pkt.data(), recvLen, &sent, &addr);
            }

            ch.queuedCount.store(0, std::memory_order_relaxed);
            HANDLE old = ch.handle.exchange(nullptr);
            if (old) g_api.Close(old);
            else g_api.Close(h);
        }
        ch.queuedCount.store(0, std::memory_order_relaxed);
        HANDLE old = ch.handle.exchange(nullptr);
        if (old) g_api.Close(old);
    }

    static void Frame() {
        static bool workersStarted = false;
        if (!workersStarted) {
            workersStarted = true;
            s_ghostDelay.running.store(true);
            s_ghostDelay.worker = std::thread([] { DelayWorker(s_ghostDelay, true); });
            s_fakeDelay.running.store(true);
            s_fakeDelay.worker  = std::thread([] { DelayWorker(s_fakeDelay, false); });
        }

        // Exclusividad entre Ghost Lag y Fake Lag para evitar conflictos de filtro
        static bool prevGhost = false, prevFake = false;
        if (GhostLagEnabled && !prevGhost) FakeLagEnabled = false;
        else if (FakeLagEnabled && !prevFake) GhostLagEnabled = false;

        if (!GhostLagEnabled && prevGhost) WakeRecv(s_ghostDelay.handle.load());
        if (!FakeLagEnabled && prevFake) WakeRecv(s_fakeDelay.handle.load());

        prevGhost = GhostLagEnabled;
        prevFake  = FakeLagEnabled;
    }

    static std::string GetStatusSummary(bool& isError, bool& isActive) {
        isError = false;
        isActive = false;
        if (s_ghostDelay.handle.load()) {
            isActive = true;
            return "Ghost Lag ACTIVE (Q:" + std::to_string(s_ghostDelay.queuedCount.load()) + ")";
        }
        if (s_fakeDelay.handle.load()) {
            isActive = true;
            return "Fake Lag ACTIVE (Q:" + std::to_string(s_fakeDelay.queuedCount.load()) + ")";
        }
        DWORD err = s_ghostDelay.lastError.load();
        if (!err) err = s_fakeDelay.lastError.load();
        if (err != 0) {
            isError = true;
            return "WinDivert Err " + std::to_string(err) + (err == 5 ? " (Admin)" : "");
        }
        return "";
    }

    static void StopAll() {
        GhostLagEnabled = false;
        FakeLagEnabled = false;

        s_ghostDelay.running.store(false);
        s_fakeDelay.running.store(false);

        WakeRecv(s_ghostDelay.handle.load());
        WakeRecv(s_fakeDelay.handle.load());

        if (s_ghostDelay.worker.joinable()) s_ghostDelay.worker.join();
        if (s_fakeDelay.worker.joinable())  s_fakeDelay.worker.join();
    }
}

// ==============================================================================
// SILENT AIM ENGINE (Hilo sub-ms + lectura en vivo del hueso + Dual-Slot 0x9D0/0x9D4 + EMA)
// ==============================================================================
namespace SilentAimEngine {
    struct TargetSnapshot {
        uint32_t localPlayer = 0;
        uint32_t entity = 0;
        uint32_t bonePtr = 0;
        float    dist3D = 0.0f;
        int      hitbox = 0;
        Vector3  pos{};
        Vector3  vel{};
        uint64_t stampMs = 0;
        bool     valid = false;
    };

    static std::mutex        s_mtx;
    static TargetSnapshot    s_snap;
    static std::atomic<bool> s_running{ false };
    static std::atomic<bool> s_lbuttonFiring{ false };
    static std::thread       s_worker;

    static uint64_t NowMs() {
        return static_cast<uint64_t>(GetTickCount64());
    }

    static void UpdateTarget(uint32_t localPlayer, uint32_t entity, uint32_t bonePtr, float dist3D, int hitbox, const Vector3& aimPos) {
        uint64_t now = NowMs();
        std::lock_guard<std::mutex> lock(s_mtx);
        if (s_snap.valid && s_snap.entity == entity && s_snap.stampMs > 0) {
            float dt = (float)(now - s_snap.stampMs) * 0.001f;
            if (dt > 0.002f && dt < 0.25f) {
                Vector3 instVel = (aimPos - s_snap.pos) * (1.0f / dt);
                float spd = sqrtf(instVel.x * instVel.x + instVel.y * instVel.y + instVel.z * instVel.z);
                if (spd < 25.0f) {
                    s_snap.vel.x = s_snap.vel.x * 0.45f + instVel.x * 0.55f;
                    s_snap.vel.y = s_snap.vel.y * 0.45f + instVel.y * 0.55f;
                    s_snap.vel.z = s_snap.vel.z * 0.45f + instVel.z * 0.55f;
                } else {
                    s_snap.vel = Vector3{};
                }
            }
        } else {
            s_snap.vel = Vector3{};
        }
        s_snap.localPlayer = localPlayer;
        s_snap.entity = entity;
        s_snap.bonePtr = bonePtr;
        s_snap.dist3D = dist3D;
        s_snap.hitbox = hitbox;
        s_snap.pos = aimPos;
        s_snap.stampMs = now;
        s_snap.valid = true;
    }

    static void ClearTarget() {
        std::lock_guard<std::mutex> lock(s_mtx);
        s_snap.valid = false;
        s_snap.entity = 0;
        s_snap.bonePtr = 0;
        s_snap.vel = Vector3{};
        s_snap.stampMs = 0;
    }

    static bool PushSlot(uint32_t lp, uint32_t slotOffset, const Vector3& targetPos) {
        uint32_t obj = 0;
        if (!ReadZ(lp + slotOffset, obj) || obj < 0x10000u)
            return false;

        Vector3 startPos{};
        if (!ReadZ(obj + AimSilent3, startPos) ||
            !std::isfinite(startPos.x) || !std::isfinite(startPos.y) || !std::isfinite(startPos.z) ||
            (startPos.x == 0.0f && startPos.y == 0.0f && startPos.z == 0.0f))
            return false;

        Vector3 delta = targetPos - startPos;
        if (!std::isfinite(delta.x) || !std::isfinite(delta.y) || !std::isfinite(delta.z))
            return false;

        float magSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (magSq < 1e-6f || magSq > 4000000.0f)
            return false;

        // Igual que SilentAimV2.cpp: escribir delta (aimPos - startPos) sin normalizar, 3 veces
        for (int i = 0; i < 3; ++i) {
            WriteZ<Vector3>(obj + AimSilent4, delta);
        }
        return true;
    }

    static void WorkerLoop() {
        while (s_running.load(std::memory_order_relaxed)) {
            if (!AimbotEnabled || AimSilent1 == 0 || AimSilent2 == 0) {
                Sleep(2);
                continue;
            }

            TargetSnapshot snap;
            {
                std::lock_guard<std::mutex> lock(s_mtx);
                snap = s_snap;
            }

            if (!snap.valid || snap.localPlayer == 0) {
                Sleep(1);
                continue;
            }

            uint64_t now = NowMs();
            if (now - snap.stampMs > 250) {
                Sleep(1);
                continue;
            }

            bool isShooting = false;
            ReadZ(snap.localPlayer + AimSilent1, isShooting);
            if (!isShooting && !s_lbuttonFiring.load(std::memory_order_relaxed)) {
                Sleep(1);
                continue;
            }

            // Lectura en vivo del hueso del enemigo para 0ms de desfase
            Vector3 aimPos = snap.pos;
            bool gotLiveBone = false;
            if (snap.bonePtr > 0x10000u) {
                Vector3 liveBone{};
                if (GetNodePosition(snap.bonePtr, liveBone) &&
                    (liveBone.x != 0.0f || liveBone.y != 0.0f || liveBone.z != 0.0f)) {
                    aimPos = liveBone;
                    if (snap.hitbox == 0) {
                        aimPos.y += 0.015f; // Centro exacto de la cabeza sin pasarse por encima del casco
                    }
                    gotLiveBone = true;
                }
            }

            // Hitscan en vivo: solo extrapolar si no se pudo leer el hueso en vivo
            if (SilentPrediction && !gotLiveBone) {
                float leadTime = std::min(0.08f, (float)(now - snap.stampMs) * 0.001f);
                Vector3 lead{ snap.vel.x * leadTime, snap.vel.y * leadTime, snap.vel.z * leadTime };
                float leadMag = sqrtf(lead.x * lead.x + lead.y * lead.y + lead.z * lead.z);
                if (leadMag > 0.35f) {
                    float scale = 0.35f / leadMag;
                    lead.x *= scale; lead.y *= scale; lead.z *= scale;
                }
                aimPos.x += lead.x;
                aimPos.y += lead.y;
                aimPos.z += lead.z;
            }

            // Solo escribir en AimSilent2 (0x9D0 = BrutalSilentWeaponInfo); 0x9D4/0x9D8 corrompen otros campos de LocalPlayer
            bool wroteA = PushSlot(snap.localPlayer, AimSilent2, aimPos);

            if (wroteA) {
                SwitchToThread();
            } else {
                Sleep(0);
            }
        }
    }

    static void Start() {
        if (s_running.exchange(true)) return;
        s_worker = std::thread(WorkerLoop);
    }

    static void Stop() {
        if (!s_running.exchange(false)) return;
        ClearTarget();
        if (s_worker.joinable()) s_worker.join();
    }
}

inline uint32_t ReadEntityEntry(uint32_t entities, uint32_t index);

namespace TeleSpotCombo {
    enum class State { Idle, Rising, Floating, Teleporting, Pinned };
    static State s_state = State::Idle;
    static ULONGLONG s_phaseStartMs = 0;
    static ULONGLONG s_lastStepMs = 0;
    static float s_groundY = 0.0f;
    static float s_flyY = 0.0f;
    static bool s_deltaPatched = false;
    static uint32_t s_lastCurrentGame = 0;
    static uint32_t s_lastCurrentMatch = 0;
    static Vector3 s_tpTarget = { 0.0f, 0.0f, 0.0f };
    static bool s_hasTpTarget = false;
    static bool s_arrivedAtTarget = false;

    static bool IsFiniteVec3(const Vector3& v) {
        return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    }

    static bool IsValidWorldPos(const Vector3& v) {
        return IsFiniteVec3(v) &&
               (std::abs(v.x) > 1.0f || std::abs(v.z) > 1.0f) &&
               std::abs(v.x) < 4000.0f && std::abs(v.z) < 4000.0f &&
               v.y > -300.0f && v.y < 1000.0f;
    }

    static bool GetTransformPosPtr(uint32_t transformPtr, uint32_t& outPosPtr, Vector3& outPos, uint32_t* outMatrixVal = nullptr) {
        outPosPtr = 0;
        if (outMatrixVal) *outMatrixVal = 0;
        if (transformPtr < 0x10000u) return false;
        if (!GetPosition(transformPtr, outPos) || !IsFiniteVec3(outPos)) return false;

        uint32_t tobj = 0, matrixValue = 0, matrixListValue = 0, matrixIndicesValue = 0;
        int indexValue = -1;
        if (!ReadZ(transformPtr + 0x8u, tobj) || tobj < 0x10000u) return false;
        if (!ReadZ(tobj + 0x24u, indexValue) || indexValue < 0) return false;
        if (!ReadZ(tobj + 0x20u, matrixValue) || matrixValue < 0x10000u) return false;
        if (!ReadZ(matrixValue + 0x18u, matrixListValue) || matrixListValue < 0x10000u) return false;
        if (!ReadZ(matrixValue + 0x1Cu, matrixIndicesValue) || matrixIndicesValue < 0x10000u) return false;

        int rootIdx = indexValue;
        int parentIdx = -1;
        for (int tries = 0; tries < 50; ++tries) {
            if (!ReadZ<int>((uint32_t)(rootIdx * 4 + matrixIndicesValue), parentIdx)) break;
            if (parentIdx < 0) break;
            rootIdx = parentIdx;
        }
        if (rootIdx < 0) return false;

        if (outMatrixVal) *outMatrixVal = matrixValue;
        outPosPtr = matrixListValue + (uint32_t)rootIdx * 0x30u;
        return true;
    }

    static bool GetLocalMatrixPtr(uint32_t localPlayer, uint32_t& outPosPtr, Vector3& outPos, uint32_t* outMatrixVal = nullptr) {
        outPosPtr = 0;
        uint32_t localRootBonePtr = 0;
        if (!ReadZ(localPlayer + Root, localRootBonePtr) || localRootBonePtr < 0x10000u) return false;
        uint32_t tv = 0;
        if (!ReadZ(localRootBonePtr + 0x8u, tv) || tv < 0x10000u) return false;
        return GetTransformPosPtr(tv, outPosPtr, outPos, outMatrixVal);
    }

    static constexpr int kMaxScanPtrs = 8;
    struct WriteTargets {
        uint32_t rootPosPtr = 0;        // matrixListValue + rootIdx * 0x30
        uint32_t cachedPosPtr = 0;      // Entity.m_CachedTransform (0x38) TMatrix pos
        uint32_t legacyMatPosPtr = 0;   // matrixValue + 0x60 si coincide con curPos
        uint32_t cctPosPtr = 0;         // PhysicalCCT->Transform (0x188) TMatrix pos
        uint32_t physxPosPtrs[kMaxScanPtrs]{}; // Player.GFLBFKKDAMK (0x14E8)
        int      physxCount = 0;
        uint32_t scoutPosPtrs[kMaxScanPtrs]{}; // LevelScout.GFLBFKKDAMK (0x1A24)
        int      scoutCount = 0;
        uint32_t shadowPosPtrs[kMaxScanPtrs]{}; // PlayerNetwork.m_ShadowState (0x1A60)
        int      shadowCount = 0;
        uint32_t netPosPtrs[kMaxScanPtrs]{};   // PlayerNetwork sync vectors (0x1AC4, 0x1B00..0x1B18)
        int      netCount = 0;
        uint32_t cctExtraPosPtrs[kMaxScanPtrs]{};
        int      cctExtraCount = 0;
        uint32_t nativeCcPosPtrs[kMaxScanPtrs]{}; // native Unity CharacterController (0x348->0x8->child+0x12C)
        int      nativeCcCount = 0;
        uint32_t nativeCcDoublePtrs[kMaxScanPtrs]{}; // native PhysX PxController PxExtendedVec3 double[3] (+0x1B8)
        double   nativeCcDoubleYOffs[kMaxScanPtrs]{};
        int      nativeCcDoubleCount = 0;
        uint32_t cctBase = 0;           // PhysicalCCT (dumpv2.cs: localPlayer + 0x188, nunca 0x348!)
        uint32_t blockMovePtr = 0;      // Player.BlockUserMoveControl (0x18D8)
    };

    struct SavedState {
        bool savedCct = false;
        uint32_t cctBase = 0;
        uint8_t origServerDriven = 1;
        uint8_t origSolveCol = 1;
        uint8_t origUseGravity = 1;
        float origGravityScale = 1.0f;
        uint8_t origMoveInAir = 0;
    };

    static Vector3 GetMapMarkedLoc(uint32_t currentGame) {
        Vector3 zero = { 0.0f, 0.0f, 0.0f };
        if (currentGame == 0) return zero;
        uint32_t uiScene = 0;
        if (!ReadZ(currentGame + 0x8, uiScene) || uiScene == 0) return zero;

        // dumpv2.cs: BaseGame.m_UIScene(0x8) -> m_BigMapCtrl(0x240) -> m_MapContentCtrl(0x5C) -> m_LocalMapMarkController(0x94) -> m_pos(0x60)
        uint32_t bigMap = 0, mapContent = 0, localMark = 0;
        if (ReadZ(uiScene + 0x240, bigMap) && bigMap != 0 &&
            ReadZ(bigMap + 0x5C, mapContent) && mapContent != 0 &&
            ReadZ(mapContent + 0x94, localMark) && localMark != 0) {
            Vector3 markPos{};
            if (ReadZ(localMark + 0x60, markPos) && IsValidWorldPos(markPos)) {
                return markPos;
            }
        }
        return zero;
    }

    static uint32_t s_lastStaticFacade = 0;
    static uint32_t s_lastLocalPlayer = 0;
    static Vector3 s_stepPos = { 0.0f, 0.0f, 0.0f };
    static std::atomic<bool> s_writerRunning{ false };
    static std::thread s_writerThread;
    static std::mutex s_posMutex;
    static std::mutex s_writeMtx;
    static Vector3 s_targetWritePos = { 0.0f, 0.0f, 0.0f };
    static WriteTargets s_targets{};
    static WriteTargets s_cachedTargets{};
    static uint32_t s_cachedForPlayer = 0;
    static SavedState s_saved{};
    static std::atomic<bool> s_writeActive{ false };
    static char s_diagTag[144] = "";
    static char s_fdDiag[40] = "";
    static char s_diagReport[224] = "";
    static float s_origFixedDelta = 0.033f;
    static Vector3 s_tpOrigin = { 0.0f, 0.0f, 0.0f };
    static Vector3 s_lastTargetSnapshot = { 0.0f, 0.0f, 0.0f };
    static uint32_t s_startValidTick = 0;
    static ULONGLONG s_postCheckAtMs = 0;
    static int s_postStage = 0;
    static ULONGLONG s_lastReportUntilMs = 0;
    static ULONGLONG s_lastStepLogMs = 0;
    static bool s_netPulseTriggered = false;

    static std::mutex s_logMtx;
    static std::wstring s_logPathW;
    static char s_logPathUtf8[260] = "";
    static bool s_logInitialized = false;

    static void ResolveLogPathLocked() {
        if (s_logInitialized) return;
        s_logInitialized = true;

        std::vector<std::wstring> dirs;
        std::wstring modD = NetLagManager::ModuleDir();
        std::wstring exeD = NetLagManager::ExeDir();
        if (!modD.empty()) dirs.push_back(modD);
        if (!exeD.empty() && _wcsicmp(exeD.c_str(), modD.c_str()) != 0) dirs.push_back(exeD);
        wchar_t userProf[MAX_PATH] = {};
        if (GetEnvironmentVariableW(L"USERPROFILE", userProf, MAX_PATH) > 0) {
            dirs.push_back(std::wstring(userProf) + L"\\Desktop");
        }
        wchar_t tmpBuf[MAX_PATH] = {};
        DWORD tmpLen = GetTempPathW(MAX_PATH, tmpBuf);
        if (tmpLen > 0 && tmpLen < MAX_PATH) {
            std::wstring td(tmpBuf);
            while (!td.empty() && (td.back() == L'\\' || td.back() == L'/')) td.pop_back();
            dirs.push_back(td);
        }

        for (const auto& d : dirs) {
            if (d.empty()) continue;
            std::wstring candidate = d + L"\\telespot_log.txt";
            FILE* f = nullptr;
            if (_wfopen_s(&f, candidate.c_str(), L"a") == 0 && f != nullptr) {
                SYSTEMTIME st{};
                GetLocalTime(&st);
                fprintf(f, "\n=== TeleSpot Log Session [%04u-%02u-%02u %02u:%02u:%02u] ===\n",
                    (unsigned)st.wYear, (unsigned)st.wMonth, (unsigned)st.wDay,
                    (unsigned)st.wHour, (unsigned)st.wMinute, (unsigned)st.wSecond);
                fclose(f);
                s_logPathW = candidate;
                WideCharToMultiByte(CP_UTF8, 0, candidate.c_str(), -1, s_logPathUtf8, sizeof(s_logPathUtf8), nullptr, nullptr);
                break;
            }
        }
    }

    static const char* GetLogPath() {
        std::lock_guard<std::mutex> lk(s_logMtx);
        ResolveLogPathLocked();
        return s_logPathUtf8;
    }

    static void LogFmt(const char* fmt, ...) {
        char msg[1024];
        va_list args;
        va_start(args, fmt);
        vsnprintf(msg, sizeof(msg), fmt, args);
        va_end(args);

        SYSTEMTIME st{};
        GetLocalTime(&st);

        std::lock_guard<std::mutex> lk(s_logMtx);
        ResolveLogPathLocked();
        if (s_logPathW.empty()) return;
        FILE* f = nullptr;
        if (_wfopen_s(&f, s_logPathW.c_str(), L"a") == 0 && f != nullptr) {
            fprintf(f, "[%02u:%02u:%02u.%03u] %s\n",
                (unsigned)st.wHour, (unsigned)st.wMinute, (unsigned)st.wSecond, (unsigned)st.wMilliseconds, msg);
            fclose(f);
        }
    }

    // WinDivert pulse seguro para WinDivert 1.3 (hilo persistente sin .join() en Present)
    static std::atomic<bool> s_netWorkerRunning{ false };
    static std::atomic<bool> s_netPulseActive{ false };
    static std::atomic<ULONGLONG> s_netPulseUntil{ 0 };
    static std::atomic<uint32_t> s_netGen{ 0 };
    static HANDLE s_netHandle = nullptr;
    static std::mutex s_netMtx;
    static std::thread s_netThread;
    static char s_netDiag[24] = "";

    static void EnsureNetWorker() {
        if (s_netWorkerRunning.exchange(true)) return;
        s_netThread = std::thread([]() {
            const char* kTpFilt = "outbound and udp and udp.DstPort >= 10000 and udp.DstPort <= 20000";
            struct Pkt { std::vector<uint8_t> data; WINDIVERT_ADDRESS addr; };
            std::vector<Pkt> held;
            std::vector<uint8_t> buf(0x10000);
            HANDLE h = nullptr;
            uint32_t activeGen = 0;

            auto flushAndClose = [&]() {
                if (h && h != INVALID_HANDLE_VALUE) {
                    for (const auto& pkt : held) {
                        UINT sent = 0;
                        NetLagManager::g_api.Send(h, pkt.data.data(), (UINT)pkt.data.size(), &sent, const_cast<WINDIVERT_ADDRESS*>(&pkt.addr));
                    }
                    held.clear();
                    {
                        std::lock_guard<std::mutex> lk(s_netMtx);
                        s_netHandle = nullptr;
                    }
                    NetLagManager::g_api.Close(h);
                    h = nullptr;
                } else {
                    held.clear();
                }
            };

            while (s_netWorkerRunning.load()) {
                bool want = s_netPulseActive.load() && TeleSpotUseNet && !GhostLagEnabled && !FakeLagEnabled;
                if (want && GetTickCount64() >= s_netPulseUntil.load()) {
                    s_netPulseActive.store(false);
                    want = false;
                }

                if (!want) {
                    flushAndClose();
                    Sleep(15);
                    continue;
                }

                uint32_t curGen = s_netGen.load();
                if (h && activeGen != curGen) {
                    flushAndClose();
                }

                if (!NetLagManager::g_apiLoaded.load()) {
                    std::string msg;
                    if (!NetLagManager::LoadApi(msg)) {
                        snprintf(s_netDiag, sizeof(s_netDiag), "|WD:NoDLL");
                        s_netPulseActive.store(false);
                        continue;
                    }
                }

                if (!h || h == INVALID_HANDLE_VALUE) {
                    {
                        std::lock_guard<std::mutex> guard(NetLagManager::g_apiMutex);
                        h = NetLagManager::g_api.Open(kTpFilt, WINDIVERT_LAYER_NETWORK, 0, 0);
                        if (!h || h == INVALID_HANDLE_VALUE) {
                            std::string drvMsg;
                            if (NetLagManager::EnsureDriver(drvMsg)) {
                                h = NetLagManager::g_api.Open(kTpFilt, WINDIVERT_LAYER_NETWORK, 0, 0);
                            }
                        }
                    }
                    if (!h || h == INVALID_HANDLE_VALUE) {
                        h = nullptr;
                        snprintf(s_netDiag, sizeof(s_netDiag), "|WD:E%lu", GetLastError());
                        s_netPulseActive.store(false);
                        continue;
                    }
                    activeGen = curGen;
                    NetLagManager::TuneQueue(h);
                    {
                        std::lock_guard<std::mutex> lk(s_netMtx);
                        s_netHandle = h;
                    }
                    snprintf(s_netDiag, sizeof(s_netDiag), "|WD:OK");
                }

                UINT len = 0;
                WINDIVERT_ADDRESS addr{};
                if (!NetLagManager::g_api.Recv(h, buf.data(), (UINT)buf.size(), &len, &addr) || len == 0) {
                    flushAndClose();
                    s_netPulseActive.store(false);
                    continue;
                }

                // Si ya vencio, cambio de pulso o se apago, enviar este paquete y soltar todos los retenidos
                if (!s_netPulseActive.load() || s_netGen.load() != activeGen || GetTickCount64() >= s_netPulseUntil.load()) {
                    UINT sent = 0;
                    NetLagManager::g_api.Send(h, buf.data(), len, &sent, &addr);
                    if (s_netGen.load() == activeGen) s_netPulseActive.store(false);
                    flushAndClose();
                    continue;
                }

                if (held.size() < 1024) {
                    Pkt pkt;
                    pkt.data.assign(buf.data(), buf.data() + len);
                    pkt.addr = addr;
                    held.push_back(std::move(pkt));
                } else {
                    UINT sent = 0;
                    NetLagManager::g_api.Send(h, buf.data(), len, &sent, &addr);
                }
            }
            flushAndClose();
        });
        s_netThread.detach();
    }

    static void StopNetPulse() {
        s_netPulseActive.store(false);
        std::lock_guard<std::mutex> lk(s_netMtx);
        if (s_netHandle && s_netHandle != INVALID_HANDLE_VALUE && NetLagManager::g_apiLoaded.load()) {
            NetLagManager::WakeRecv(s_netHandle);
        }
    }

    static void StartNetPulse(DWORD holdMaxMs = 450) {
        if (!TeleSpotUseNet) {
            s_netDiag[0] = '\0';
            return;
        }
        if (GhostLagEnabled || FakeLagEnabled) {
            snprintf(s_netDiag, sizeof(s_netDiag), "|WD:Lag");
            return;
        }
        EnsureNetWorker();
        s_netPulseUntil.store(GetTickCount64() + holdMaxMs);
        s_netGen.fetch_add(1);
        s_netPulseActive.store(true);
    }

    static void ScanStructForVec3(uint32_t base, uint32_t startOff, uint32_t endOff, const Vector3& refPos, uint32_t* outPtrs, int& outCount, bool reset = true, float maxDist = 2.0f) {
        if (reset) outCount = 0;
        if (base < 0x10000u) return;
        for (uint32_t off = startOff; off <= endOff && outCount < kMaxScanPtrs; off += 4u) {
            Vector3 v{};
            if (ReadZ(base + off, v) && IsValidWorldPos(v) && Vector3::Distance(v, refPos) < maxDist) {
                outPtrs[outCount++] = base + off;
                off += 8u; // saltar los 12 bytes del Vector3 encontrado
            }
        }
    }

    static void AddVerifiedVec3Offsets(uint32_t base, const uint32_t* offs, size_t count, const Vector3& refPos, float maxDist, uint32_t* outPtrs, int& outCount) {
        outCount = 0;
        if (base < 0x10000u) return;
        for (size_t i = 0; i < count && outCount < kMaxScanPtrs; ++i) {
            Vector3 v{};
            if (ReadZ(base + offs[i], v) && IsValidWorldPos(v) && Vector3::Distance(v, refPos) < maxDist) {
                outPtrs[outCount++] = base + offs[i];
            }
        }
    }

    static bool ResolveTargets(uint32_t localPlayer, Vector3& outCurPos, WriteTargets& out) {
        out = WriteTargets{};
        uint32_t matrixValue = 0;
        if (!GetLocalMatrixPtr(localPlayer, out.rootPosPtr, outCurPos, &matrixValue)) return false;

        if (s_cachedForPlayer == localPlayer && s_cachedTargets.rootPosPtr != 0) {
            out = s_cachedTargets;
            uint32_t freshRoot = 0;
            if (GetLocalMatrixPtr(localPlayer, freshRoot, outCurPos, &matrixValue)) {
                out.rootPosPtr = freshRoot;
            }
            return true;
        }

        // Entity.m_CachedTransform (dumpv2.cs: Entity + 0x38, UnityEngine.Transform)
        uint32_t cachedTf = 0, cachedPosPtr = 0;
        Vector3 cachedPos{};
        const char* ctCode = "0";
        if (ReadZ(localPlayer + 0x38u, cachedTf) && cachedTf > 0x10000u &&
            GetTransformPosPtr(cachedTf, cachedPosPtr, cachedPos)) {
            if (cachedPosPtr == out.rootPosPtr) {
                ctCode = "=";
            } else if (Vector3::Distance(cachedPos, outCurPos) < 15.0f) {
                out.cachedPosPtr = cachedPosPtr;
                ctCode = "1";
            } else {
                ctCode = "f";
            }
        }

        // Legacy matrix + 0x60 solo si coincide con la posicion real
        if (matrixValue > 0x10000u) {
            Vector3 legPos{};
            if (ReadZ(matrixValue + 0x60u, legPos) && IsValidWorldPos(legPos) &&
                Vector3::Distance(legPos, outCurPos) < 5.0f) {
                out.legacyMatPosPtr = matrixValue + 0x60u;
            }
        }

        // Player.GFLBFKKDAMK (dumpv2.cs: localPlayer + 0x14E8, backpointer +0x8 == localPlayer, Vector3 reales en 0x34..0x54)
        uint32_t px = 0, pxOwner = 0;
        char pxCode[12] = "p0";
        Vector3 px34{}, px40{}, px4C{};
        if (ReadZ(localPlayer + 0x14E8u, px) && px > 0x10000u) {
            ReadZ(px + 0x34u, px34);
            ReadZ(px + 0x40u, px40);
            ReadZ(px + 0x4Cu, px4C);
            if (ReadZ(px + 0x8u, pxOwner) && pxOwner == localPlayer) {
                ScanStructForVec3(px, 0x34u, 0x54u, outCurPos, out.physxPosPtrs, out.physxCount, true, 15.0f);
                snprintf(pxCode, sizeof(pxCode), "%d", out.physxCount);
            } else {
                snprintf(pxCode, sizeof(pxCode), "o!");
            }
        }

        // LevelScout.GFLBFKKDAMK (dumpv2.cs: localPlayer + 0x1A24, Vector3 en 0x8 y 0x14)
        uint32_t sc = 0;
        char scCode[8] = "s0";
        Vector3 sc8{}, sc14{};
        if (ReadZ(localPlayer + 0x1A24u, sc) && sc > 0x10000u) {
            ReadZ(sc + 0x08u, sc8);
            ReadZ(sc + 0x14u, sc14);
            ScanStructForVec3(sc, 0x08u, 0x1Cu, outCurPos, out.scoutPosPtrs, out.scoutCount, true, 15.0f);
            snprintf(scCode, sizeof(scCode), "%d", out.scoutCount);
        }

        // ShadowState (dumpv2.cs: PlayerNetwork.m_ShadowState = 0x1A60, Vector3 exactos en 0x1C, 0x28, 0x84, 0x94, 0xA0)
        uint32_t sb = 0;
        Vector3 sb1C{}, sb28{}, sb84{}, sb94{}, sbA0{};
        if (ReadZ(localPlayer + (uint32_t)Player_ShadowBase, sb) && sb > 0x10000u) {
            ReadZ(sb + 0x1Cu, sb1C); ReadZ(sb + 0x28u, sb28);
            ReadZ(sb + 0x84u, sb84); ReadZ(sb + 0x94u, sb94); ReadZ(sb + 0xA0u, sbA0);
            static constexpr uint32_t kShadowVecOffs[] = { 0x1Cu, 0x28u, 0x84u, 0x94u, 0xA0u };
            AddVerifiedVec3Offsets(sb, kShadowVecOffs, 5, outCurPos, 15.0f, out.shadowPosPtrs, out.shadowCount);
        }

        // PlayerNetwork campos directos Vector3 (dumpv2.cs: 0x1AC4, 0x1B00, 0x1B0C, 0x1B18)
        Vector3 pnAC4{}, pnB00{}, pnB0C{}, pnB18{};
        {
            ReadZ(localPlayer + 0x1AC4u, pnAC4); ReadZ(localPlayer + 0x1B00u, pnB00);
            ReadZ(localPlayer + 0x1B0Cu, pnB0C); ReadZ(localPlayer + 0x1B18u, pnB18);
            static constexpr uint32_t kNetVecOffs[] = { 0x1AC4u, 0x1B00u, 0x1B0Cu, 0x1B18u };
            AddVerifiedVec3Offsets(localPlayer, kNetVecOffs, 4, outCurPos, 15.0f, out.netPosPtrs, out.netCount);
        }

        // Diagnostico de solo lectura: cuales campos Vector3 verificados de Player coinciden con outCurPos
        char pvBuf[36] = "0";
        char pvFull[160] = "none";
        {
            static constexpr uint32_t kPlayerVecOffs[] = {
                0x7Cu, 0xA0u, 0x18Cu, 0x1FCu, 0x218u, 0x714u, 0x720u, 0x730u,
                0xB9Cu, 0xD84u, 0xD90u, 0xD9Cu, 0xDA8u, 0xDB8u, 0xDD0u, 0xE34u,
                0xE9Cu, 0xF2Cu, 0xF38u, 0x1118u, 0x11B8u, 0x1218u, 0x1270u, 0x127Cu,
                0x1288u, 0x12A0u, 0x134Cu, 0x13ACu, 0x14C4u, 0x14D0u, 0x1520u, 0x1548u,
                0x15CCu, 0x15D8u, 0x15E4u, 0x168Cu, 0x17FCu, 0x1920u, 0x1934u
            };
            int pvHits = 0;
            size_t pvLen = 0, fullLen = 0;
            for (uint32_t off : kPlayerVecOffs) {
                Vector3 v{};
                if (ReadZ(localPlayer + off, v) && IsValidWorldPos(v) && Vector3::Distance(v, outCurPos) < 3.0f) {
                    if (pvHits < 3) {
                        int n = snprintf(pvBuf + pvLen, sizeof(pvBuf) - pvLen, "%s%X", pvHits ? "," : "", off);
                        if (n > 0 && pvLen + (size_t)n < sizeof(pvBuf)) pvLen += (size_t)n;
                    }
                    int nf = snprintf(pvFull + fullLen, sizeof(pvFull) - fullLen, "%s0x%X(%.2f,%.2f,%.2f)",
                        pvHits ? " " : "", off, v.x, v.y, v.z);
                    if (nf > 0 && fullLen + (size_t)nf < sizeof(pvFull)) fullLen += (size_t)nf;
                    ++pvHits;
                }
            }
        }

        // PhysicalCCT REAL (dumpv2.cs: localPlayer + 0x188; 0x348 es UnityEngine.CharacterController!)
        // NUNCA aplicar offsets de PhysicalCCT sobre 0x348 para no corromper el heap/UnityEngine
        uint32_t unityCct = 0;
        ReadZ(localPlayer + 0x348u, unityCct);
        uint32_t pcct = 0, linkedUnityCct = 0;
        int pcMode = 0;
        if (ReadZ(localPlayer + 0x188u, pcct) && pcct > 0x10000u && pcct != localPlayer) {
            if (unityCct > 0x10000u && ReadZ(pcct + 0x184u, linkedUnityCct) && linkedUnityCct == unityCct) {
                out.cctBase = pcct;
                uint32_t cctTf = 0, cctPosPtr = 0;
                Vector3 cctPos{};
                if (ReadZ(pcct + 0x188u, cctTf) && cctTf > 0x10000u &&
                    GetTransformPosPtr(cctTf, cctPosPtr, cctPos) &&
                    Vector3::Distance(cctPos, outCurPos) < 15.0f) {
                    out.cctPosPtr = cctPosPtr;
                }
                static constexpr uint32_t kCctVecOffs[] = { 0x138u, 0x144u, 0x18Cu, 0x198u, 0x1A4u };
                AddVerifiedVec3Offsets(pcct, kCctVecOffs, 5, outCurPos, 15.0f, out.cctExtraPosPtrs, out.cctExtraCount);
                pcMode = out.cctPosPtr ? 2 : 1;
            } else {
                pcMode = -1;
            }
        }

        // Player.BlockUserMoveControl (dumpv2.cs: 0x18D8) & TeleportFrameCount (0x750)
        uint8_t bm = 255;
        if (ReadZ(localPlayer + 0x18D8u, bm) && bm <= 1) out.blockMovePtr = localPlayer + 0x18D8u;
        int tpFrameCnt = 0;
        ReadZ(localPlayer + 0x750u, tpFrameCnt);

        // Sonda de SOLO LECTURA para descubrir donde vive PhysX PxController / native CharacterController
        auto readBytesSafe = [](uint32_t addr, uint8_t* dst, size_t len) -> bool {
            size_t off = 0;
            while (off < len) {
                uint32_t cur = addr + (uint32_t)off;
                size_t pageRem = 0x1000u - (size_t)(cur & 0xFFFu);
                size_t chunk = (len - off < pageRem) ? (len - off) : pageRem;
                uintptr_t phys = 0;
                if (!ConvertZ(cur, phys)) return false;
                if (zHookRead(pVMAddr, phys, dst + off, chunk) != 0) return false;
                off += chunk;
            }
            return true;
        };

        uint32_t nativeCC = 0;
        char ccProbeBuf[320] = "none";
        if (unityCct > 0x10000u && ReadZ(unityCct + 0x8u, nativeCC) && nativeCC > 0x10000u) {
            std::vector<uint8_t> rawCC(0x240);
            int ccHits = 0;
            size_t ccLen = 0;
            auto appendHit = [&](const char* kind, uint32_t ptr, uint32_t off, double x, double y, double z) {
                if (ccHits >= 8) return;
                if (ccHits == 0) ccProbeBuf[0] = '\0';
                int n = snprintf(ccProbeBuf + ccLen, sizeof(ccProbeBuf) - ccLen,
                    "%s%s@0x%X+0x%X(%.2f,%.2f,%.2f)", ccHits ? " " : "", kind, ptr, off, x, y, z);
                if (n > 0 && ccLen + (size_t)n < sizeof(ccProbeBuf)) ccLen += (size_t)n;
                ++ccHits;
            };
            auto scanBufForCur = [&](const std::vector<uint8_t>& buf, uint32_t basePtr, uint32_t maxOff) {
                for (uint32_t off = 0; off + 12 <= maxOff && ccHits < 8; off += 4u) {
                    float fx = 0.0f, fy = 0.0f, fz = 0.0f;
                    memcpy(&fx, buf.data() + off, 4);
                    memcpy(&fy, buf.data() + off + 4, 4);
                    memcpy(&fz, buf.data() + off + 8, 4);
                    if (std::isfinite(fx) && std::isfinite(fy) && std::isfinite(fz) &&
                        fabsf(fx - outCurPos.x) < 0.35f && fabsf(fz - outCurPos.z) < 0.35f &&
                        fabsf(fy - outCurPos.y) < 4.0f) {
                        appendHit("F3", basePtr, off, fx, fy, fz);
                        if (out.nativeCcCount < kMaxScanPtrs) {
                            out.nativeCcPosPtrs[out.nativeCcCount++] = basePtr + off;
                        }
                    }
                    if ((off + 24 <= maxOff) && ((off & 7u) == 0 || (off & 3u) == 0)) {
                        double dx = 0.0, dy = 0.0, dz = 0.0;
                        memcpy(&dx, buf.data() + off, 8);
                        memcpy(&dy, buf.data() + off + 8, 8);
                        memcpy(&dz, buf.data() + off + 16, 8);
                        if (std::isfinite(dx) && std::isfinite(dy) && std::isfinite(dz) &&
                            fabs(dx - (double)outCurPos.x) < 0.35 && fabs(dz - (double)outCurPos.z) < 0.35 &&
                            fabs(dy - (double)outCurPos.y) < 4.0) {
                            appendHit("D3", basePtr, off, dx, dy, dz);
                            if (out.nativeCcDoubleCount < kMaxScanPtrs) {
                                out.nativeCcDoublePtrs[out.nativeCcDoubleCount] = basePtr + off;
                                out.nativeCcDoubleYOffs[out.nativeCcDoubleCount] = dy - (double)outCurPos.y;
                                ++out.nativeCcDoubleCount;
                            }
                        }
                    }
                }
            };
            if (readBytesSafe(nativeCC, rawCC.data(), rawCC.size())) {
                scanBufForCur(rawCC, nativeCC, (uint32_t)rawCC.size());
                uint32_t seenPtrs[16]{};
                int seenCount = 0;
                std::vector<uint8_t> childBuf(0x240);
                for (uint32_t off = 0x4u; off + 4 <= 0x200u && seenCount < 16 && ccHits < 8; off += 4u) {
                    uint32_t p = 0;
                    memcpy(&p, rawCC.data() + off, 4);
                    if (p < 0x10000000u || p > 0xF5000000u || (p & 3u) != 0 || p == unityCct || p == localPlayer) continue;
                    bool dup = false;
                    for (int k = 0; k < seenCount; ++k) if (seenPtrs[k] == p) { dup = true; break; }
                    if (dup) continue;
                    seenPtrs[seenCount++] = p;
                    if (readBytesSafe(p, childBuf.data(), childBuf.size())) {
                        scanBufForCur(childBuf, p, (uint32_t)childBuf.size());
                    }
                }
            }
        }

        snprintf(s_diagTag, sizeof(s_diagTag), "TCT%s+PX%s+SC%s+SB%d+PN%d+PC%d+NC%d/%d+CC%d%s|PV:%s",
            ctCode,
            pxCode,
            scCode,
            out.shadowCount,
            out.netCount,
            pcMode,
            out.nativeCcCount,
            out.nativeCcDoubleCount,
            (unityCct > 0x10000u) ? 1 : 0,
            out.legacyMatPosPtr ? (out.legacyMatPosPtr == out.rootPosPtr ? "+Meq" : "+M60") : "",
            pvBuf);

        LogFmt("[RESOLVE] lp=0x%X rootPtr=0x%X cur=(%.2f,%.2f,%.2f) CT(%s tf=0x%X p=0x%X pos=%.2f,%.2f,%.2f) M60(mat=0x%X p=0x%X) CC=0x%X(nat=0x%X) PCCT=0x%X(link=0x%X,mode=%d) BM=0x%X tpFC=%d",
            localPlayer, out.rootPosPtr, outCurPos.x, outCurPos.y, outCurPos.z,
            ctCode, cachedTf, cachedPosPtr, cachedPos.x, cachedPos.y, cachedPos.z,
            matrixValue, out.legacyMatPosPtr, unityCct, nativeCC, pcct, linkedUnityCct, pcMode, out.blockMovePtr, tpFrameCnt);
        LogFmt("[CC_PROBE] nativeCC=0x%X hits=%s", nativeCC, ccProbeBuf);
        LogFmt("[RESOLVE_SUB] PX(ptr=0x%X own=0x%X code=%s 34=%.2f,%.2f,%.2f 40=%.2f,%.2f,%.2f 4C=%.2f,%.2f,%.2f) SC(ptr=0x%X code=%s 8=%.2f,%.2f,%.2f 14=%.2f,%.2f,%.2f)",
            px, pxOwner, pxCode, px34.x, px34.y, px34.z, px40.x, px40.y, px40.z, px4C.x, px4C.y, px4C.z,
            sc, scCode, sc8.x, sc8.y, sc8.z, sc14.x, sc14.y, sc14.z);
        LogFmt("[RESOLVE_NET] SB(ptr=0x%X hits=%d 1C=%.2f,%.2f,%.2f 28=%.2f,%.2f,%.2f 84=%.2f,%.2f,%.2f 94=%.2f,%.2f,%.2f A0=%.2f,%.2f,%.2f) PN(hits=%d AC4=%.2f,%.2f,%.2f B00=%.2f,%.2f,%.2f B0C=%.2f,%.2f,%.2f B18=%.2f,%.2f,%.2f)",
            sb, out.shadowCount, sb1C.x, sb1C.y, sb1C.z, sb28.x, sb28.y, sb28.z, sb84.x, sb84.y, sb84.z, sb94.x, sb94.y, sb94.z, sbA0.x, sbA0.y, sbA0.z,
            out.netCount, pnAC4.x, pnAC4.y, pnAC4.z, pnB00.x, pnB00.y, pnB00.z, pnB0C.x, pnB0C.y, pnB0C.z, pnB18.x, pnB18.y, pnB18.z);
        LogFmt("[RESOLVE_PV] %s", pvFull);
        {
            uint32_t uc = 0, arr = 0, len = 0, a0 = 0;
            Vector3 d0{};
            ReadZ(localPlayer + 0x344u, uc);
            if (uc > 0x10000u) ReadZ(uc + 0x34u, arr);
            if (arr > 0x10000u) {
                ReadZ(arr + 0xCu, len);
                if (len > 0 && len <= 16 && ReadZ(arr + 0x10u, a0) && a0 > 0x10000u) {
                    ReadZ(a0 + 0x8u, d0);
                }
            }
            LogFmt("[RESOLVE_UC] uc=0x%X arr=0x%X len=%u a0=0x%X dir=(%.2f,%.2f,%.2f)", uc, arr, len, a0, d0.x, d0.y, d0.z);
        }

        s_cachedTargets = out;
        s_cachedForPlayer = localPlayer;
        return true;
    }

    static void SaveAndPatchFlags(const WriteTargets& t) {
        if (t.cctBase != 0 && !s_saved.savedCct) {
            s_saved.cctBase = t.cctBase;
            ReadZ(t.cctBase + 0x28u, s_saved.origServerDriven);
            ReadZ(t.cctBase + 0x7Du, s_saved.origSolveCol);
            ReadZ(t.cctBase + 0x38u, s_saved.origUseGravity);
            ReadZ(t.cctBase + 0x3Cu, s_saved.origGravityScale);
            ReadZ(t.cctBase + 0x74u, s_saved.origMoveInAir);
            s_saved.savedCct = true;
        }
    }

    static void RestoreSavedFlags() {
        std::lock_guard<std::mutex> wlk(s_writeMtx);
        if (s_saved.savedCct && s_saved.cctBase != 0) {
            WriteZ<uint8_t>(s_saved.cctBase + 0x28u, s_saved.origServerDriven);
            WriteZ<uint8_t>(s_saved.cctBase + 0x7Du, s_saved.origSolveCol);
            WriteZ<uint8_t>(s_saved.cctBase + 0x38u, s_saved.origUseGravity);
            WriteZ<float>(s_saved.cctBase + 0x3Cu, s_saved.origGravityScale);
            WriteZ<uint8_t>(s_saved.cctBase + 0x74u, s_saved.origMoveInAir);
        }
        s_saved = SavedState{};
    }

    static void WriteAllTargets(const WriteTargets& t, const Vector3& pos) {
        std::lock_guard<std::mutex> wlk(s_writeMtx);
        if (!s_writeActive.load()) return;
        if (t.rootPosPtr != 0)        WriteZ<Vector3>(t.rootPosPtr, pos);
        if (t.cachedPosPtr != 0)      WriteZ<Vector3>(t.cachedPosPtr, pos);
        if (t.legacyMatPosPtr != 0)   WriteZ<Vector3>(t.legacyMatPosPtr, pos);
        if (t.cctPosPtr != 0)         WriteZ<Vector3>(t.cctPosPtr, pos);
        for (int i = 0; i < t.physxCount; ++i)    WriteZ<Vector3>(t.physxPosPtrs[i], pos);
        for (int i = 0; i < t.scoutCount; ++i)    WriteZ<Vector3>(t.scoutPosPtrs[i], pos);
        for (int i = 0; i < t.shadowCount; ++i)   WriteZ<Vector3>(t.shadowPosPtrs[i], pos);
        for (int i = 0; i < t.netCount; ++i)      WriteZ<Vector3>(t.netPosPtrs[i], pos);
        for (int i = 0; i < t.cctExtraCount; ++i) WriteZ<Vector3>(t.cctExtraPosPtrs[i], pos);
        for (int i = 0; i < t.nativeCcCount; ++i) WriteZ<Vector3>(t.nativeCcPosPtrs[i], pos);
        for (int i = 0; i < t.nativeCcDoubleCount; ++i) {
            struct DoubleVec3 { double x, y, z; } dv{
                (double)pos.x,
                (double)pos.y + t.nativeCcDoubleYOffs[i],
                (double)pos.z
            };
            WriteZ<DoubleVec3>(t.nativeCcDoublePtrs[i], dv);
        }
        if (t.cctBase != 0) {
            WriteZ<uint8_t>(t.cctBase + 0x28u, 0);    // CCT_IsServerDriven = false
            WriteZ<uint8_t>(t.cctBase + 0x7Du, 0);    // CCT_SolveMovementCollisions = false
            WriteZ<uint8_t>(t.cctBase + 0x38u, 0);    // CCT_UseGravity = false
            WriteZ<float>(t.cctBase + 0x3Cu, 0.0f);   // CCT_GravityScale = 0
            WriteZ<uint8_t>(t.cctBase + 0x74u, 1);    // CCT_CanMoveInAir = true
        }
        if (t.blockMovePtr != 0)      WriteZ<uint8_t>(t.blockMovePtr, 0);
    }

    static void EnsureWriterThread() {
        if (s_writerRunning.exchange(true)) return;
        s_writerThread = std::thread([]() {
            while (s_writerRunning.load()) {
                if (s_writeActive.load()) {
                    Vector3 p;
                    WriteTargets t;
                    {
                        std::lock_guard<std::mutex> lk(s_posMutex);
                        p = s_targetWritePos;
                        t = s_targets;
                    }
                    WriteAllTargets(t, p);
                    std::this_thread::sleep_for(std::chrono::milliseconds(2));
                } else {
                    std::this_thread::sleep_for(std::chrono::milliseconds(5));
                }
            }
        });
        s_writerThread.detach();
    }

    static bool ReadLiveFixedDelta(uint32_t staticGameFacade, uint32_t currentGame, uint32_t currentMatch, uint32_t& outTs, float& outCur, uint8_t& outUsing, const char*& outTag) {
        auto tryObj = [&](uint32_t obj, uint32_t off, const char* tag) -> bool {
            if (obj == 0) return false;
            uint32_t ts = 0;
            if (!ReadZ(obj + off, ts) || ts == 0) return false;
            float cur = 0.0f;
            if (!ReadZ(ts + 0x24u, cur)) return false;
            if (!std::isfinite(cur) || cur < 0.000001f || cur > 0.5f) return false;
            uint8_t usingFd = 255;
            ReadZ(ts + 0x20u, usingFd);
            outTs = ts;
            outCur = cur;
            outUsing = usingFd;
            outTag = tag;
            return true;
        };
        if (tryObj(currentGame, 0x10u, "G10")) return true;
        if (tryObj(currentMatch, 0x8u, "M8")) return true;
        if (tryObj(staticGameFacade, 0x10u, "F10")) return true;
        outTs = 0;
        outCur = 0.0f;
        outUsing = 255;
        outTag = "FD0";
        return false;
    }

    static bool SetFixedDelta(uint32_t staticGameFacade, uint32_t currentGame, uint32_t currentMatch, float val, bool captureOrig = false) {
        uint32_t ts = 0;
        float cur = 0.0f;
        uint8_t usingFd = 255;
        const char* tag = "FD0";
        if (!ReadLiveFixedDelta(staticGameFacade, currentGame, currentMatch, ts, cur, usingFd, tag)) {
            snprintf(s_fdDiag, sizeof(s_fdDiag), "|FD:0");
            return false;
        }
        if (captureOrig && cur >= 0.005f && cur <= 0.25f) {
            s_origFixedDelta = cur;
        }
        WriteZ<float>(ts + 0x24u, val);
        snprintf(s_fdDiag, sizeof(s_fdDiag), "|%s:%.4f>%.4f:u%u", tag, cur, val, (unsigned)usingFd);
        if (std::fabs(cur - val) > 0.0005f || captureOrig) {
            LogFmt("[FIXED_DELTA] tag=%s ts=0x%X cur=%.5f new=%.5f orig=%.5f u=%u",
                tag, ts, cur, val, s_origFixedDelta, (unsigned)usingFd);
        }
        return true;
    }

    static void LogLiveSnapshot(const char* tag, uint32_t staticGameFacade, uint32_t currentGame, uint32_t currentMatch, uint32_t localPlayer, const char* extra = nullptr) {
        uint32_t dummyPtr = 0, tick = 0, ts = 0, sb = 0;
        Vector3 realPos{}, mainPosSnap{}, sb1C{}, sb28{};
        float fdCur = 0.0f;
        uint8_t fdU = 255;
        const char* fdTag = "FD0";
        bool hasReal = (localPlayer != 0) && GetLocalMatrixPtr(localPlayer, dummyPtr, realPos);
        if (localPlayer != 0) {
            ReadZ(localPlayer + 0x1A58u, tick);
            uint32_t mTf = 0;
            if (ReadZ(localPlayer + MainCameraTransform, mTf) && mTf > 0x10000u) {
                GetPosition(mTf, mainPosSnap);
            }
            if (ReadZ(localPlayer + (uint32_t)Player_ShadowBase, sb) && sb > 0x10000u) {
                ReadZ(sb + 0x1Cu, sb1C);
                ReadZ(sb + 0x28u, sb28);
            }
        }
        ReadLiveFixedDelta(staticGameFacade, currentGame, currentMatch, ts, fdCur, fdU, fdTag);
        float dOrig = hasReal ? Vector3::Distance(realPos, s_tpOrigin) : -1.0f;
        float dTgt = hasReal ? Vector3::Distance(realPos, s_hasTpTarget ? s_tpTarget : s_lastTargetSnapshot) : -1.0f;
        float dStep = hasReal ? Vector3::Distance(realPos, s_stepPos) : -1.0f;
        LogFmt("[%s] real=(%.2f,%.2f,%.2f) cam=(%.2f,%.2f,%.2f) step=(%.2f,%.2f,%.2f) tgt=(%.2f,%.2f,%.2f) dOrig=%.2f dTgt=%.2f dStep=%.2f fd=%s:%.5f(u%u) tick=%u sb1C=(%.2f,%.2f,%.2f) sb28=(%.2f,%.2f,%.2f)%s%s",
            tag,
            realPos.x, realPos.y, realPos.z,
            mainPosSnap.x, mainPosSnap.y, mainPosSnap.z,
            s_stepPos.x, s_stepPos.y, s_stepPos.z,
            s_hasTpTarget ? s_tpTarget.x : s_lastTargetSnapshot.x,
            s_hasTpTarget ? s_tpTarget.y : s_lastTargetSnapshot.y,
            s_hasTpTarget ? s_tpTarget.z : s_lastTargetSnapshot.z,
            dOrig, dTgt, dStep, fdTag, fdCur, (unsigned)fdU, tick,
            sb1C.x, sb1C.y, sb1C.z, sb28.x, sb28.y, sb28.z,
            extra ? " " : "", extra ? extra : "");
    }

    static void SetMoveInput(uint32_t localPlayer, float joyX, float joyY, bool active) {
        if (localPlayer <= 0x10000u) return;
        uint32_t uc = 0, axisArr = 0, axisLen = 0, axis0 = 0;
        if (!ReadZ(localPlayer + 0x344u, uc) || uc <= 0x10000u) return;
        if (!ReadZ(uc + 0x34u, axisArr) || axisArr <= 0x10000u) return;
        if (!ReadZ(axisArr + 0xCu, axisLen) || axisLen == 0 || axisLen > 16) return;
        if (!ReadZ(axisArr + 0x10u, axis0) || axis0 <= 0x10000u) return;
        if (active) {
            Vector3 dir{ joyX, joyY, 0.0f };
            WriteZ<Vector3>(axis0 + 0x8u, dir);
            WriteZ<uint8_t>(axis0 + 0x36u, 1);
            WriteZ<uint8_t>(axis0 + 0x37u, 1);
            WriteZ<uint8_t>(axis0 + 0x38u, 1);
            WriteZ<uint8_t>(axis0 + 0x3Cu, 1);
        } else {
            Vector3 zero{ 0.0f, 0.0f, 0.0f };
            WriteZ<Vector3>(axis0 + 0x8u, zero);
            WriteZ<uint8_t>(axis0 + 0x37u, 0);
            WriteZ<uint8_t>(axis0 + 0x38u, 0);
            WriteZ<uint8_t>(axis0 + 0x3Cu, 0);
        }
    }

    static void FinishToIdle(const char* reason = "done") {
        SetMoveInput(s_lastLocalPlayer, 0.0f, 0.0f, false);
        const bool hadTpTarget = s_hasTpTarget;
        if (hadTpTarget && s_lastLocalPlayer != 0) {
            uint32_t dummyPtr = 0;
            Vector3 postPos{};
            uint32_t endTick = 0;
            ReadZ(s_lastLocalPlayer + 0x1A58u, endTick);
            s_lastTargetSnapshot = s_tpTarget;
            if (GetLocalMatrixPtr(s_lastLocalPlayer, dummyPtr, postPos)) {
                float dOrig = Vector3::Distance(postPos, s_tpOrigin);
                float dTgt = Vector3::Distance(postPos, s_lastTargetSnapshot);
                snprintf(s_diagReport, sizeof(s_diagReport),
                    "Fin [%s%s] dOrig=%.1fm dTgt=%.1fm tick=%u->%u",
                    s_diagTag, s_fdDiag, dOrig, dTgt, s_startValidTick, endTick);
            } else {
                snprintf(s_diagReport, sizeof(s_diagReport),
                    "Fin [%s%s] tick=%u->%u",
                    s_diagTag, s_fdDiag, s_startValidTick, endTick);
            }
            char extraBuf[64];
            snprintf(extraBuf, sizeof(extraBuf), "reason=%s startTick=%u", reason, s_startValidTick);
            LogLiveSnapshot("FIN", s_lastStaticFacade, s_lastCurrentGame, s_lastCurrentMatch, s_lastLocalPlayer, extraBuf);
            s_postStage = 0;
            s_postCheckAtMs = GetTickCount64() + 500;
            s_lastReportUntilMs = GetTickCount64() + 12000;
        }
        s_writeActive.store(false);
        StopNetPulse();
        {
            std::lock_guard<std::mutex> lk(s_posMutex);
            s_targets = WriteTargets{};
        }
        s_cachedTargets = WriteTargets{};
        s_cachedForPlayer = 0;
        RestoreSavedFlags();
        if (s_deltaPatched && (s_lastStaticFacade != 0 || s_lastCurrentGame != 0 || s_lastCurrentMatch != 0)) {
            SetFixedDelta(s_lastStaticFacade, s_lastCurrentGame, s_lastCurrentMatch, s_origFixedDelta, false);
        }
        s_deltaPatched = false;
        s_hasTpTarget = false;
        s_arrivedAtTarget = false;
        s_netPulseTriggered = false;
        s_netDiag[0] = '\0';
        s_state = State::Idle;
    }

    static void Stop() {
        FinishToIdle("stop");
        TeleSpotEnabled = false;
    }

    static const char* GetStatus() {
        static char buf[224];
        switch (s_state) {
        case State::Rising:
            snprintf(buf, sizeof(buf), "TeleSpot: Subiendo [%s%s%s]", s_diagTag, s_fdDiag, s_netDiag);
            return buf;
        case State::Floating:
            snprintf(buf, sizeof(buf), "TeleSpot: Flotando [%s%s%s] (Apaga para TP)", s_diagTag, s_fdDiag, s_netDiag);
            return buf;
        case State::Teleporting:
            snprintf(buf, sizeof(buf), "TeleSpot: TP [%s%s%s]!", s_diagTag, s_fdDiag, s_netDiag);
            return buf;
        case State::Pinned:
            snprintf(buf, sizeof(buf), "TeleSpot: Clavado [%s%s%s] (Activa para soltar)", s_diagTag, s_fdDiag, s_netDiag);
            return buf;
        default:
            return "";
        }
    }

    static const char* GetDiagReport() {
        return s_diagReport;
    }

    static bool ShouldDrawHudOverlay() {
        return s_state != State::Idle || (s_diagReport[0] != '\0' && GetTickCount64() < s_lastReportUntilMs);
    }

    static void Tick(uint32_t staticGameFacade, uint32_t currentGame, uint32_t currentMatch, uint32_t localPlayer, uint32_t entities, int entitiesCount, float camFwdX = 0.0f, float camFwdZ = 1.0f) {
        EnsureWriterThread();
        if (staticGameFacade != 0) s_lastStaticFacade = staticGameFacade;
        if (currentGame != 0) s_lastCurrentGame = currentGame;
        if (currentMatch != 0) s_lastCurrentMatch = currentMatch;
        if (localPlayer != 0) s_lastLocalPlayer = localPlayer;

        ULONGLONG now = GetTickCount64();

        static bool s_prevGhost = false, s_prevFake = false;
        if (GhostLagEnabled != s_prevGhost || FakeLagEnabled != s_prevFake) {
            s_prevGhost = GhostLagEnabled;
            s_prevFake = FakeLagEnabled;
            if (s_state != State::Idle || now < s_lastReportUntilMs) {
                LogLiveSnapshot("NET_TOGGLE", staticGameFacade, currentGame, currentMatch, localPlayer,
                    GhostLagEnabled ? "ghost=1" : "ghost=0");
            }
        }

        if (!TeleSpotEnabled) {
            if (s_state == State::Rising || s_state == State::Floating) {
                s_state = State::Teleporting;
                s_phaseStartMs = now;
                s_lastStepMs = now;
                s_lastStepLogMs = 0;
                s_hasTpTarget = false;
                s_arrivedAtTarget = false;
                s_netPulseTriggered = false;
            } else if (s_state == State::Idle) {
                if (s_deltaPatched || s_saved.savedCct) FinishToIdle("idle_cleanup");
                if (s_postCheckAtMs != 0 && now >= s_postCheckAtMs && localPlayer != 0) {
                    static constexpr const char* kPostTags[3] = { "POST_500ms", "POST_1500ms", "POST_3000ms" };
                    int stage = s_postStage;
                    if (stage >= 0 && stage < 3) {
                        LogLiveSnapshot(kPostTags[stage], staticGameFacade, currentGame, currentMatch, localPlayer);
                    }
                    uint32_t dummyPtr = 0;
                    Vector3 postPos{};
                    uint32_t postTick = 0;
                    ReadZ(localPlayer + 0x1A58u, postTick);
                    if (stage == 1 && GetLocalMatrixPtr(localPlayer, dummyPtr, postPos)) {
                        float dOrig = Vector3::Distance(postPos, s_tpOrigin);
                        float dTgt = Vector3::Distance(postPos, s_lastTargetSnapshot);
                        const char* verdict = (dTgt < 4.5f) ? "EN TARGET" : (dOrig < 4.5f ? "REGRESO" : "PARCIAL");
                        snprintf(s_diagReport, sizeof(s_diagReport),
                            "Post1.5s %s [%s%s] dO=%.1fm dT=%.1fm t=%u->%u",
                            verdict, s_diagTag, s_fdDiag, dOrig, dTgt, s_startValidTick, postTick);
                        s_lastReportUntilMs = now + 15000;
                    }
                    s_postStage++;
                    if (s_postStage == 1) s_postCheckAtMs = now + 1000;
                    else if (s_postStage == 2) s_postCheckAtMs = now + 1500;
                    else s_postCheckAtMs = 0;
                }
                return;
            }
        } else {
            if (s_state == State::Pinned) {
                // Pulsar/activar de nuevo estando clavado -> soltar al jugador donde quedo
                TeleSpotEnabled = false;
                FinishToIdle("userRelease");
                return;
            }
            if (s_state == State::Idle || s_state == State::Teleporting) {
                WriteTargets t{};
                Vector3 curPos{};
                s_cachedForPlayer = 0; // forzar escaneo limpio al iniciar
                if (!ResolveTargets(localPlayer, curPos, t)) return;
                SaveAndPatchFlags(t);
                s_tpOrigin = curPos;
                ReadZ(localPlayer + 0x1A58u, s_startValidTick);
                s_postCheckAtMs = 0;
                s_postStage = 0;
                s_lastStepLogMs = 0;
                s_groundY = curPos.y;
                s_flyY = curPos.y;
                s_phaseStartMs = now;
                s_lastStepMs = now;
                s_hasTpTarget = false;
                s_arrivedAtTarget = false;
                LogFmt("[START] mode=%d h=%.1f wd=%d pinUnfreeze=%d ghost=%d fake=%d origin=(%.2f,%.2f,%.2f) startTick=%u game=0x%X match=0x%X facade=0x%X diag=%s",
                    TeleSpotMode, TeleSpotHeight, TeleSpotUseNet ? 1 : 0, TeleSpotPinUnfreeze ? 1 : 0,
                    GhostLagEnabled ? 1 : 0, FakeLagEnabled ? 1 : 0,
                    curPos.x, curPos.y, curPos.z, s_startValidTick,
                    currentGame, currentMatch, staticGameFacade, s_diagTag);
                if (TeleSpotMode != 2) {
                    if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f, true)) {
                        s_deltaPatched = true;
                    }
                    s_state = State::Rising;
                } else {
                    s_deltaPatched = false;
                    s_state = State::Floating;
                    LogFmt("[FLOAT] mode2_ground groundY=%.2f", s_groundY);
                }
                {
                    std::lock_guard<std::mutex> lk(s_posMutex);
                    s_targets = t;
                    s_targetWritePos = curPos;
                }
                s_writeActive.store(true);
            }
        }

        if (s_state == State::Rising) {
            if (TeleSpotMode != 2 && SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                s_deltaPatched = true;
            }
            ULONGLONG dtMs = now - s_lastStepMs;
            const float maxY = s_groundY + ((TeleSpotMode == 2) ? TeleSpotHeight : 3.0f);
            if (dtMs > 0) {
                s_lastStepMs = now;
                s_flyY += 0.12f * ((float)dtMs / 33.0f);
                if (s_flyY >= maxY) {
                    s_flyY = maxY;
                    s_state = State::Floating;
                    LogFmt("[FLOAT] reached groundY=%.2f flyY=%.2f", s_groundY, s_flyY);
                }
            }
            WriteTargets t{};
            Vector3 curPos{};
            if (ResolveTargets(localPlayer, curPos, t)) {
                SaveAndPatchFlags(t);
                Vector3 up = { curPos.x, s_flyY, curPos.z };
                {
                    std::lock_guard<std::mutex> lk(s_posMutex);
                    s_targets = t;
                    s_targetWritePos = up;
                }
                s_writeActive.store(true);
            }
            return;
        }

        if (s_state == State::Floating) {
            if (TeleSpotMode == 2) {
                s_writeActive.store(false);
                return;
            }
            if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                s_deltaPatched = true;
            }
            WriteTargets t{};
            Vector3 curPos{};
            if (ResolveTargets(localPlayer, curPos, t)) {
                SaveAndPatchFlags(t);
                Vector3 hold = { curPos.x, s_flyY, curPos.z };
                {
                    std::lock_guard<std::mutex> lk(s_posMutex);
                    s_targets = t;
                    s_targetWritePos = hold;
                }
                s_writeActive.store(true);
            }
            return;
        }

        if (s_state == State::Pinned) {
            if (!TeleSpotPinUnfreeze || (now - s_phaseStartMs < 250)) {
                if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                    s_deltaPatched = true;
                }
            } else if (s_deltaPatched) {
                SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                s_deltaPatched = false;
            }
            WriteTargets t{};
            Vector3 curPos{};
            if (ResolveTargets(localPlayer, curPos, t)) {
                SaveAndPatchFlags(t);
                {
                    std::lock_guard<std::mutex> lk(s_posMutex);
                    s_targets = t;
                    s_targetWritePos = s_tpTarget;
                }
                s_writeActive.store(true);
            }
            if (now - s_lastStepLogMs >= 150) {
                s_lastStepLogMs = now;
                LogLiveSnapshot("PIN", staticGameFacade, currentGame, currentMatch, localPlayer);
            }
            return;
        }

        if (s_state == State::Teleporting) {
            static int s_burstPhase = 0; // 0 = smooth segment, 1 = settle wait
            static ULONGLONG s_burstStartMs = 0;
            static Vector3 s_segStartPos{};
            static float s_prevSettleDist = FLT_MAX;
            static int s_stuckCount = 0;
            bool skipWriteThisFrame = false;

            if (!s_hasTpTarget) {
                s_burstPhase = 0;
                s_burstStartMs = now;
                s_prevSettleDist = FLT_MAX;
                s_stuckCount = 0;
                Vector3 target = GetMapMarkedLoc(currentGame);
                const char* targetSrc = IsValidWorldPos(target) ? "MapMark" : "Enemy";
                WriteTargets t{};
                Vector3 localPos{};
                if (!ResolveTargets(localPlayer, localPos, t)) {
                    FinishToIdle("resolve_fail");
                    return;
                }
                s_stepPos = localPos;
                if (!IsValidWorldPos(s_tpOrigin)) s_tpOrigin = localPos;
                if (s_startValidTick == 0) ReadZ(localPlayer + 0x1A58u, s_startValidTick);
                if (!IsValidWorldPos(target)) {
                    if (entities != 0 && entitiesCount > 0) {
                        float closestDist = FLT_MAX;
                        int maxCount = (entitiesCount > 150) ? 150 : entitiesCount;
                        for (int i = 0; i < maxCount; i++) {
                            uint32_t p = ReadEntityEntry(entities, i);
                            if (p == 0 || p == localPlayer) continue;
                            bool isDead = false;
                            if (ReadZ(p + Player_IsDead, isDead) && isDead) continue;
                            if (!IsTeam) {
                                uint32_t avatarMgr = 0, avatar = 0, avatarData = 0;
                                bool sameTeam = false;
                                if (ReadZ(p + AvatarManager, avatarMgr) && avatarMgr != 0 &&
                                    ReadZ(avatarMgr + Avatar, avatar) && avatar != 0 &&
                                    ReadZ(avatar + Avatar_Data, avatarData) && avatarData != 0 &&
                                    ReadZ(avatarData + Avatar_Data_IsTeam, sameTeam) && sameTeam) {
                                    continue;
                                }
                            }
                            uint32_t bonePtr = 0;
                            Vector3 ePos{};
                            if ((!ReadZ(p + Head, bonePtr) || bonePtr == 0 || !GetNodePosition(bonePtr, ePos)) &&
                                (!ReadZ(p + Root, bonePtr) || bonePtr == 0 || !GetNodePosition(bonePtr, ePos))) {
                                continue;
                            }
                            if (!IsValidWorldPos(ePos)) continue;
                            float d = Vector3::Distance(localPos, ePos);
                            if (d < closestDist) {
                                closestDist = d;
                                target = ePos;
                            }
                        }
                    }
                }

                if (IsValidWorldPos(target)) {
                    const float useH = (TeleSpotMode == 2) ? 0.0f : TeleSpotHeight;
                    s_tpTarget = { target.x, target.y + useH, target.z };
                    s_hasTpTarget = true;
                    s_arrivedAtTarget = false;
                    s_lastStepMs = now;
                    s_phaseStartMs = now;
                    LogFmt("[TP_TARGET] src=%s mode=%d local=(%.2f,%.2f,%.2f) rawTgt=(%.2f,%.2f,%.2f) tpTgt=(%.2f,%.2f,%.2f) initDist=%.2fm tick=%u",
                        targetSrc, TeleSpotMode, localPos.x, localPos.y, localPos.z,
                        target.x, target.y, target.z, s_tpTarget.x, s_tpTarget.y, s_tpTarget.z,
                        Vector3::Distance(localPos, s_tpTarget), s_startValidTick);

                    if (TeleSpotMode == 3) {
                        // Modo 3: Freeze + Instant TP + Auto-Soltar (WinDivert opcional)
                        s_stepPos = s_tpTarget;
                        s_netPulseTriggered = true;
                        StartNetPulse(450);
                        LogFmt("[MODE] InstantTP_Release netDiag=%s", s_netDiag);
                    } else if (TeleSpotMode == 1) {
                        // Modo 1: Pin Directo (clava instantaneo en destino hasta pulsar de nuevo)
                        s_stepPos = s_tpTarget;
                        s_netPulseTriggered = true;
                        StartNetPulse(450);
                        if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                            s_deltaPatched = true;
                        }
                        SaveAndPatchFlags(t);
                        {
                            std::lock_guard<std::mutex> lk(s_posMutex);
                            s_targets = t;
                            s_targetWritePos = s_tpTarget;
                        }
                        s_writeActive.store(true);
                        s_state = State::Pinned;
                        LogFmt("[MODE] PinDirecto pinUnfreeze=%d netDiag=%s", TeleSpotPinUnfreeze ? 1 : 0, s_netDiag);
                        LogLiveSnapshot("PIN_ENTER", staticGameFacade, currentGame, currentMatch, localPlayer);
                    } else if (TeleSpotMode == 0) {
                        // Modo 0: Step + Pin (pasos con FixedDelta congelado -> queda clavado en destino sin rollback fisico)
                        LogFmt("[MODE] StepThenPin netDiag=%s", s_netDiag);
                    } else {
                        // Modo 2: Step + Auto-Soltar (segmentos suaves 0.25m/33ms hasta 2.0m + 250ms settle + UserControlAxis)
                        if (s_deltaPatched) {
                            SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                            s_deltaPatched = false;
                        }
                        s_stepPos = localPos;
                        s_segStartPos = localPos;
                        s_burstPhase = 0;
                        s_burstStartMs = now;
                        s_lastStepMs = now;
                        s_prevSettleDist = Vector3::Distance(localPos, s_tpTarget);
                        s_stuckCount = 0;
                        LogFmt("[MODE] StepAutoRelease segSmooth=1 seg=2.0m step=0.25m/33ms fd=%.5f", s_origFixedDelta);
                    }
                } else {
                    FinishToIdle("noTarget");
                    return;
                }
            }

            if (s_hasTpTarget && s_state == State::Teleporting) {
                if (TeleSpotMode == 3) {
                    // Instant TP + Soltar: mantener congelado 450ms con WinDivert opcional y luego descongelar 250ms aun clavado
                    if (now - s_phaseStartMs < 450) {
                        if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                            s_deltaPatched = true;
                        }
                    } else if (now - s_phaseStartMs < 700) {
                        if (s_deltaPatched) {
                            SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                            s_deltaPatched = false;
                        }
                    } else {
                        FinishToIdle("instant_done");
                        return;
                    }
                    if (now - s_lastStepLogMs >= 150) {
                        s_lastStepLogMs = now;
                        LogLiveSnapshot("INSTANT", staticGameFacade, currentGame, currentMatch, localPlayer);
                    }
                } else if (TeleSpotMode == 2) {
                    const float kStepDist = 0.25f;
                    const ULONGLONG kStepIntervalMs = 33;
                    const float kSegmentMax = 2.0f;
                    const ULONGLONG kSettleWaitMs = 250;
                    const ULONGLONG stepTimeoutMs = 30000;

                    if (s_deltaPatched) {
                        SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                        s_deltaPatched = false;
                    }

                    if (s_burstPhase == 0) {
                        float dx = s_tpTarget.x - s_stepPos.x;
                        float dy = s_tpTarget.y - s_stepPos.y;
                        float dz = s_tpTarget.z - s_stepPos.z;
                        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
                        float xzLen = sqrtf(dx * dx + dz * dz);
                        if (xzLen > 0.05f) {
                            Vector3 dirXZ{ dx / xzLen, 0.0f, dz / xzLen };
                            Vector3 fwd = Normalize(Vector3{ camFwdX, 0.0f, camFwdZ });
                            Vector3 rgt{ fwd.z, 0.0f, -fwd.x };
                            float joyX = dirXZ.x * rgt.x + dirXZ.z * rgt.z;
                            float joyY = dirXZ.x * fwd.x + dirXZ.z * fwd.z;
                            SetMoveInput(localPlayer, joyX, joyY, true);
                        }
                        if (now - s_lastStepMs >= kStepIntervalMs) {
                            s_lastStepMs = now;
                            if (dist <= kStepDist) {
                                s_stepPos = s_tpTarget;
                            } else {
                                float inv = kStepDist / dist;
                                s_stepPos = { s_stepPos.x + dx * inv, s_stepPos.y + dy * inv, s_stepPos.z + dz * inv };
                            }
                            float segMoved = Vector3::Distance(s_segStartPos, s_stepPos);
                            float remDist = Vector3::Distance(s_stepPos, s_tpTarget);
                            snprintf(s_diagReport, sizeof(s_diagReport), "Step [%s%s] rem=%.1fm", s_diagTag, s_fdDiag, remDist);
                            s_lastReportUntilMs = now + 12000;
                            if (remDist <= 0.25f || segMoved >= kSegmentMax) {
                                s_writeActive.store(false);
                                RestoreSavedFlags();
                                SetMoveInput(localPlayer, 0.0f, 0.0f, false);
                                s_burstPhase = 1;
                                s_burstStartMs = now;
                                skipWriteThisFrame = true;
                                LogLiveSnapshot("SEG_REL", staticGameFacade, currentGame, currentMatch, localPlayer);
                            }
                        }
                    } else {
                        skipWriteThisFrame = true;
                        if (now - s_burstStartMs >= kSettleWaitMs) {
                            Vector3 curNow{};
                            uint32_t dPtr = 0;
                            if (!GetLocalMatrixPtr(localPlayer, dPtr, curNow)) {
                                FinishToIdle("matrix_lost");
                                return;
                            }
                            LogLiveSnapshot("SETTLE", staticGameFacade, currentGame, currentMatch, localPlayer);
                            float dist = Vector3::Distance(curNow, s_tpTarget);
                            snprintf(s_diagReport, sizeof(s_diagReport), "Settle [%s%s] rem=%.1fm", s_diagTag, s_fdDiag, dist);
                            s_lastReportUntilMs = now + 12000;
                            if (dist <= 0.8f) {
                                FinishToIdle("step_done");
                                return;
                            }
                            if (dist > s_prevSettleDist - 0.3f) {
                                ++s_stuckCount;
                                if (s_stuckCount >= 3) {
                                    LogFmt("[ABORT_STUCK] dist=%.2f prev=%.2f", dist, s_prevSettleDist);
                                    FinishToIdle("stuck");
                                    return;
                                }
                            } else {
                                s_stuckCount = 0;
                            }
                            s_prevSettleDist = dist;
                            s_stepPos = curNow;
                            s_segStartPos = curNow;
                            s_burstPhase = 0;
                            s_lastStepMs = now;
                            skipWriteThisFrame = false;
                        }
                    }
                    if (now - s_phaseStartMs >= stepTimeoutMs) {
                        FinishToIdle("step_timeout");
                        return;
                    }
                } else {
                    // Modo 0 = Step + Pin (pasos congelados) | Modo 2 = Step + Auto-Soltar (FixedDelta normal, velocidad server-safe)
                    const bool stayPinned = (TeleSpotMode == 0);
                    const bool serverSafe = (TeleSpotMode == 2);
                    const ULONGLONG stepIntervalMs = serverSafe ? 33 : 25;
                    const float maxStep = stayPinned ? 2.5f : 0.25f;
                    const ULONGLONG frozenHoldMs = serverSafe ? 0 : 200;
                    const ULONGLONG totalSettleMs = frozenHoldMs + (serverSafe ? 150 : 250);
                    const ULONGLONG stepTimeoutMs = 30000;

                    float dx = s_tpTarget.x - s_stepPos.x;
                    float dy = s_tpTarget.y - s_stepPos.y;
                    float dz = s_tpTarget.z - s_stepPos.z;
                    float dist = sqrtf(dx * dx + dy * dy + dz * dz);

                    if (!serverSafe && dist <= 15.0f && !s_netPulseTriggered) {
                        s_netPulseTriggered = true;
                        StartNetPulse(450);
                    }

                    if (!s_arrivedAtTarget && dist > 0.25f) {
                        if (serverSafe) {
                            if (s_deltaPatched) {
                                SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                                s_deltaPatched = false;
                            }
                        } else if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                            s_deltaPatched = true;
                        }
                        if (now - s_lastStepMs >= stepIntervalMs) {
                            s_lastStepMs = now;
                            if (dist <= maxStep) {
                                s_stepPos = s_tpTarget;
                                s_arrivedAtTarget = true;
                                s_phaseStartMs = now;
                                LogLiveSnapshot("ARRIVED", staticGameFacade, currentGame, currentMatch, localPlayer);
                            } else {
                                float inv = maxStep / dist;
                                s_stepPos.x += dx * inv;
                                s_stepPos.y += dy * inv;
                                s_stepPos.z += dz * inv;
                            }
                            Vector3 curNow{};
                            uint32_t dPtr = 0;
                            float realDist = -1.0f;
                            if (GetLocalMatrixPtr(localPlayer, dPtr, curNow)) {
                                realDist = Vector3::Distance(curNow, s_tpTarget);
                            }
                            snprintf(s_diagReport, sizeof(s_diagReport), "Step [%s%s] real=%.1fm step=%.1fm", s_diagTag, s_fdDiag, realDist, dist);
                            s_lastReportUntilMs = now + 12000;
                            if (now - s_lastStepLogMs >= 150) {
                                s_lastStepLogMs = now;
                                LogLiveSnapshot("STEP", staticGameFacade, currentGame, currentMatch, localPlayer);
                            }
                        }
                    } else {
                        if (!s_arrivedAtTarget) {
                            s_stepPos = s_tpTarget;
                            s_arrivedAtTarget = true;
                            s_phaseStartMs = now;
                            LogLiveSnapshot("ARRIVED", staticGameFacade, currentGame, currentMatch, localPlayer);
                        }
                        if (stayPinned) {
                            WriteTargets t{};
                            Vector3 curPos{};
                            if (ResolveTargets(localPlayer, curPos, t)) {
                                SaveAndPatchFlags(t);
                                {
                                    std::lock_guard<std::mutex> lk(s_posMutex);
                                    s_targets = t;
                                    s_targetWritePos = s_tpTarget;
                                }
                                s_writeActive.store(true);
                            }
                            s_state = State::Pinned;
                            LogFmt("[MODE] StepArrived_Pinned pinUnfreeze=%d", TeleSpotPinUnfreeze ? 1 : 0);
                            LogLiveSnapshot("PIN_ENTER", staticGameFacade, currentGame, currentMatch, localPlayer);
                            return;
                        }
                        ULONGLONG elapsed = now - s_phaseStartMs;
                        if (elapsed < frozenHoldMs) {
                            if (SetFixedDelta(staticGameFacade, currentGame, currentMatch, 0.00001f)) {
                                s_deltaPatched = true;
                            }
                        } else if (elapsed < totalSettleMs) {
                            if (s_deltaPatched) {
                                SetFixedDelta(staticGameFacade, currentGame, currentMatch, s_origFixedDelta, false);
                                s_deltaPatched = false;
                            }
                        } else {
                            FinishToIdle("step_done");
                            return;
                        }
                    }
                    if (!s_arrivedAtTarget && (now - s_phaseStartMs >= stepTimeoutMs)) {
                        FinishToIdle("step_timeout");
                        return;
                    }
                }

                if (!skipWriteThisFrame) {
                    WriteTargets t{};
                    Vector3 curPos{};
                    if (ResolveTargets(localPlayer, curPos, t)) {
                        SaveAndPatchFlags(t);
                        {
                            std::lock_guard<std::mutex> lk(s_posMutex);
                            s_targets = t;
                            s_targetWritePos = s_stepPos;
                        }
                        s_writeActive.store(true);
                    }
                }
            }
        }
    }
}

namespace Fakelag
{
    static std::atomic<bool> activo{ false };
    static std::atomic<bool> threadRunning{ false };
    static std::atomic<bool> forceOff{ false };

    static std::condition_variable cv;
    static std::mutex cv_m;

    static std::atomic<uint64_t> lastStopMs{ 0 };

    static std::thread worker;

    static HANDLE hFreezeThread = nullptr;

    static uint64_t nowMs() {
        using namespace std::chrono;
        return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
    }

    static void StartFreezeThread() {
        if (hFreezeThread == nullptr) {
            
            if (!hFreezeThread) {
               
                throw std::runtime_error("CreateThread(FreezeThreadKyro) failed");
            }
            SetThreadPriority(hFreezeThread, THREAD_PRIORITY_BELOW_NORMAL);
        }
    }

    
    static void StopFreezeThread() {
        if (hFreezeThread) {
           
            DWORD wait = WaitForSingleObject(hFreezeThread, 200);
            CloseHandle(hFreezeThread);
            hFreezeThread = nullptr;
        }
        else {
          
        }
    }

    
    inline void ForceOff() {
        forceOff.store(true, std::memory_order_relaxed);
        cv.notify_all();
        StopFreezeThread();
    }
}

float VelocidadMagnet = 0.016f;
float FuerzaMagnet = 0.05f;
int HuesoMagnetIndex = 0;
uint32_t objetivoMagnetActual = 0;
    std::unordered_map<uint32_t, Vector3> posicionesOriginalesMagnet;
    float tiempoAtraccionMagnet = 0.0f;
    std::chrono::steady_clock::time_point ultimoDisparoMagnet;
    int cooldownDisparoMagnet = 500.0f;

    uint32_t offsetsHuesosMagnet[] = { Head, Spine, 0x1A8, Hip };


    Vector3 GetEntityRootPosition(uint32_t entity) {
        Vector3 pos = Vector3::Zero();
        uint32_t rootTransform;
        if (ReadZ(entity + Root, rootTransform)) {
            GetNodePosition(rootTransform, pos);
        }
        return pos;
    }

    struct ColorRGBA {
        float r, g, b, a;
        ColorRGBA(float r = 0, float g = 0, float b = 0, float a = 1) : r(r), g(g), b(b), a(a) {}
    };

    ColorRGBA CustomSkyColor(0.0f, 0.0f, 0.0f, 1.0f);  // Negro
    ColorRGBA OriginalSkyColor(0.0f, 0.0f, 0.0f, 1.0f);
    bool firstTimeNightMode = true;

    Vector3 GetLocalPlayerPosition()
    {
        Vector3 pos{};
        uintptr_t localPlayer;
        if (ReadZ(Il2Cpp + InitBase + LocalPlayer, localPlayer))
            ReadZ(localPlayer + Player_Data + XPose, pos);
        return pos;
    }

    float GetDistance(ImVec2 a, ImVec2 b)
    {
        float dx = a.x - b.x;
        float dy = a.y - b.y;
        return sqrtf(dx * dx + dy * dy);
    }






    bool FovShow = false;
    int Fovcosmos = 200.f;



    // SILENT HOOK



    bool GetNodePosition2(uint32_t nodeTransform, Vector3& result)
    {
        uint32_t transformValue;
        if (!ReadZ(nodeTransform + 0x8, transformValue))
        {
            result = Vector3::Zero();
            return false;
        }

        return GetPosition(transformValue, result);
    }


    inline uint32_t ReadEntityEntry(uint32_t entities, uint32_t index) {
        uint32_t entry = entities + (index * 0x10);
        int hash = 0;
        if (!ReadZ(entry + 0x0, hash) || hash < 0)
            return 0;
        uint32_t entityAddr = 0;
        if (!ReadZ(entry + 0x0C, entityAddr))
            return 0;
        return entityAddr;
    }






Matrix4x4 g_cameraMatrix;

void DrawAnimatedRainbowFOVWithGlow(ImVec2 center, float radius, float lineThickness, float glowThickness, int segments = 100, float rainbowSpeed = 0.2f) {
    auto* drawList = ImGui::GetBackgroundDrawList();
    double time = ImGui::GetTime();
    float hueOffset = fmod(time * rainbowSpeed, 1.0f);
    float glowOpacity = 0.10f;
    for (float thickness = glowThickness; thickness > 1.0f; thickness -= 1.5f) {
        for (int i = 0; i < segments; ++i) {
            float a0 = (2.0f * IM_PI * i) / segments;
            float a1 = (2.0f * IM_PI * (i + 1)) / segments;

            ImVec2 p0 = ImVec2(center.x + cosf(a0) * radius, center.y + sinf(a0) * radius);
            ImVec2 p1 = ImVec2(center.x + cosf(a1) * radius, center.y + sinf(a1) * radius);

            ImU32 glowColor = ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, glowOpacity));
            drawList->AddLine(p0, p1, glowColor, thickness);
        }
        glowOpacity *= 0.6f;
    }
    for (int i = 0; i < segments; ++i) {
        float a0 = (2.0f * IM_PI * i) / segments;
        float a1 = (2.0f * IM_PI * (i + 1)) / segments;
        ImVec2 p0 = ImVec2(center.x + cosf(a0) * radius, center.y + sinf(a0) * radius);
        ImVec2 p1 = ImVec2(center.x + cosf(a1) * radius, center.y + sinf(a1) * radius);
        float hue = fmod(hueOffset + (float)i / segments, 1.0f);
        ImU32 color = ImColor::HSV(hue, 1.0f, 1.0f);
        drawList->AddLine(p0, p1, color, lineThickness);
    }
}

struct SearchData {
    DWORD pid;
    HWND resultHwnd = nullptr;
};

BOOL CALLBACK EnumChildProc(HWND hWnd, LPARAM lParam) {
    char title[256];
    GetWindowTextA(hWnd, title, sizeof(title));
    std::string windowTitle(title);
    if (windowTitle == "HD-Player" || windowTitle == "_ctl.Window") {
        SearchData* data = reinterpret_cast<SearchData*>(lParam);
        data->resultHwnd = hWnd;
        return FALSE;
    }
    return TRUE;
}

BOOL CALLBACK EnumTopLevelProc(HWND hWnd, LPARAM lParam) {
    SearchData* data = reinterpret_cast<SearchData*>(lParam);
    DWORD windowPid = 0;
    GetWindowThreadProcessId(hWnd, &windowPid);
    if (windowPid == data->pid) {
        EnumChildWindows(hWnd, EnumChildProc, lParam);
        if (data->resultHwnd != nullptr)
            return FALSE;
    }
    return TRUE;
}

HWND zGetHwndBsEx()
{
    DWORD pid = GetProcZ("Bluestacks.exe");
    if (pid == 0)
    {
        pid = GetCurrentProcessId();
    }

    SearchData data;
    data.pid = pid;
    EnumWindows(EnumTopLevelProc, reinterpret_cast<LPARAM>(&data));
    return data.resultHwnd;
}


HWND hwndEmul = zGetHwndBsEx();

// Función auxiliar para obtener la posición de un hueso específico
Vector3 GetBonePos(uintptr_t player, uint32_t offset) {
    uint32_t boneTransform = 0;
    Vector3 pos = Vector3::Zero();
    if (ReadZ(player + offset, boneTransform)) {
        GetNodePosition(boneTransform, pos);
    }
    return pos;
}









///////////////////////////////////////////////////////////////////////////////////////
// aqui creamos las esp line
void ESP_line()
{

   
    static bool timerStarted = false;
    static bool timerRunning = false;
    static bool showPlayMessage = false;
    static float timeRemaining = 190.0f;
    static uint32_t prevMatchStatus = 0;
    static std::chrono::steady_clock::time_point startTime;

    if (!RenderWindow || !IsWindow(RenderWindow)) {
        RenderWindow = (hdPlayerWindow && IsWindow(hdPlayerWindow)) ? hdPlayerWindow : FindRenderWindow();
    }
    if (!RenderWindow || !IsWindow(RenderWindow)) return;

    RECT clientRect;
    POINT screenPos = { 0, 0 };
    GetClientRect(RenderWindow, &clientRect);
    ClientToScreen(RenderWindow, &screenPos);

    int x = screenPos.x;
    int y = screenPos.y;
    int width = clientRect.right;
    int height = clientRect.bottom;
    if (width <= 0 || height <= 0) return;
    Vector2 screenCenter = Vector2(x + width / 2, y + height / 2);

    if (Il2Cpp == 0) return;

    uint32_t baseGameFacade = 0;
    if (!ReadZ(Il2Cpp + InitBase, baseGameFacade) || baseGameFacade == 0) return;

    uint32_t gameFacade = 0;
    if (!ReadZ(baseGameFacade, gameFacade) || gameFacade == 0) return;

    uint32_t staticGameFacade = 0;
    if (!ReadZ(gameFacade + StaticClass, staticGameFacade) || staticGameFacade == 0) return;

    uint32_t currentGame = 0;
    if (!ReadZ(staticGameFacade, currentGame) || currentGame == 0) return;

    uint32_t currentMatch = 0;
    if (!ReadZ(currentGame + CurrentMatch, currentMatch) || currentMatch == 0) return;

    uint32_t matchStatus = 0;
    ReadZ(currentMatch + MatchStatus, matchStatus);

    static uint32_t savedLocalPlayer = 0;
    uint32_t localPlayer = 0;

    if (!ReadZ(currentMatch + LocalPlayer, localPlayer) || localPlayer == 0) {
        if (savedLocalPlayer == 0) return;
        localPlayer = savedLocalPlayer;
    }
    else {
        savedLocalPlayer = localPlayer;
    }

    uint32_t TimeGames = 0;
   
    ReadZ(currentMatch + 0x8, TimeGames);

    Vector3 mainPos = { 0.0f, 0.0f, 0.0f };
    uint32_t mainTransform = 0;
    if (ReadZ(localPlayer + MainCameraTransform, mainTransform) && mainTransform != 0) {
        GetPosition(mainTransform, mainPos);
    }

    Matrix4x4 viewMatrix = {};
    uint32_t followCamera = 0;
    uint32_t camera = 0;
    uint32_t cameraBase = 0;

    if (ReadZ(localPlayer + FollowCamera, followCamera) && followCamera != 0 &&
        ReadZ(followCamera + Camera, camera) && camera != 0 &&
        ReadZ(camera + 0x8, cameraBase) && cameraBase != 0) {
        ReadZ(cameraBase + ViewMatrix, viewMatrix);
    }

    uint32_t entityDictionary = 0;
    if (!ReadZ(currentGame + DictionaryEntities, entityDictionary) || entityDictionary == 0) return;

    int entitiesCount = 0;
    if (!ReadZ(entityDictionary + 0x10, entitiesCount)) return;

    uint32_t entities = 0;
    if (!ReadZ(entityDictionary + 0x0C, entities) || entities == 0) return;

    if (entitiesCount <= 0 || entitiesCount > 150) return;

    entities = entities + 0x10;

    if (AimbotDrawFov) {
        ImVec2 fovCenter((float)x + width * 0.5f, (float)y + height * 0.5f);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        draw->PushClipRect(ImVec2((float)x, (float)y), ImVec2((float)(x + width), (float)(y + height)), true);
        draw->AddCircle(fovCenter, AimbotFov, ImGui::GetColorU32(color_edit4), 64, 1.5f);
        draw->PopClipRect();
    }

    // (Desactivado: escribir en LocalPlayerAttributes + 0x278/0x27C al activar Silent Aim podia cerrar el juego; SilentAimV2 no lo usa)

    // Silent Aim de alta precision: seleccion de objetivo en ESP + envio a SilentAimEngine (hilo sub-ms)
    if (AimbotEnabled && localPlayer != 0) {
        SilentAimEngine::Start();
        SilentAimEngine::s_lbuttonFiring.store(!ImGui::GetIO().WantCaptureMouse && ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0), std::memory_order_relaxed);
        static uint32_t lockedEntity = 0;

        ImVec2 screenCenter(width * 0.5f, height * 0.5f);
        uint32_t bestEntity = 0;
        uint32_t bestBonePtr = 0;
        float bestDist3D = 0.0f;
        Vector3 bestAimWorld{};
        float bestScore = FLT_MAX;
        int maxCheck = (entitiesCount > 150) ? 150 : entitiesCount;

        for (int i = 0; i < maxCheck; ++i) {
            uint32_t entity = ReadEntityEntry(entities, i);
            if (entity == 0 || entity == localPlayer) continue;

            bool eDead = false, eVisible = false, eTeam = false, eKnocked = false;
            ReadZ(entity + Player_IsDead, eDead);
            if (eDead) continue;

            if (SilentIgnoreKnocked) {
                uint32_t shadowBase = 0;
                if (ReadZ(entity + Player_ShadowBase, shadowBase) && shadowBase != 0) {
                    int pose = 0;
                    if (ReadZ(shadowBase + XPose, pose) && pose == 8) eKnocked = true;
                }
                if (eKnocked) continue;
            }

            uint32_t am = 0, av = 0, ad = 0;
            if (ReadZ(entity + AvatarManager, am) && am &&
                ReadZ(am + Avatar, av) && av &&
                ReadZ(av + Avatar_Data, ad) && ad) {
                ReadZ(av + Avatar_IsVisible, eVisible);
                ReadZ(ad + Avatar_Data_IsTeam, eTeam);
            }
            if ((SilentVisibleOnly && !eVisible) || (eTeam && !ShowTeam)) continue;

            uint32_t boneOff = (SilentHitbox == 2) ? Hip : (SilentHitbox == 1 ? Spine : Head);
            uint32_t targetBonePtr = 0;
            if (!ReadZ(entity + boneOff, targetBonePtr) || targetBonePtr == 0) {
                if (!ReadZ(entity + Head, targetBonePtr) || targetBonePtr == 0) continue;
            }
            Vector3 targetWorld{};
            if (!GetNodePosition(targetBonePtr, targetWorld)) continue;
            if (targetWorld.x == 0.0f && targetWorld.y == 0.0f && targetWorld.z == 0.0f) continue;

            float playerDistance = Vector3::Distance(mainPos, targetWorld);
            if (playerDistance > AimMaxDistance) continue;

            if (SilentHitbox == 0) {
                targetWorld.y += 0.015f;
            }

            ImVec2 aim2D = WorldToScreenImVec2(viewMatrix, targetWorld, width, height);
            if (aim2D.x < 1.0f || aim2D.y < 1.0f || aim2D.x >= (float)width || aim2D.y >= (float)height) continue;

            float dx = aim2D.x - screenCenter.x;
            float dy = aim2D.y - screenCenter.y;
            float screenDist = sqrtf(dx * dx + dy * dy);
            float maxAllowedFov = (entity == lockedEntity) ? (AimbotFov * 1.15f) : AimbotFov;
            if (screenDist > maxAllowedFov) continue;

            float score = screenDist + playerDistance * 0.04f;
            if (entity == lockedEntity) score *= 0.75f;
            if (score < bestScore) {
                bestScore = score;
                bestEntity = entity;
                bestBonePtr = targetBonePtr;
                bestDist3D = playerDistance;
                bestAimWorld = targetWorld;
            }
        }

        if (bestEntity != 0) {
            lockedEntity = bestEntity;
            SilentAimEngine::UpdateTarget(localPlayer, bestEntity, bestBonePtr, bestDist3D, SilentHitbox, bestAimWorld);
        } else {
            lockedEntity = 0;
            SilentAimEngine::ClearTarget();
        }
    } else {
        SilentAimEngine::ClearTarget();
    }

    // Rage Aimbot & Memory Aim (ProyectoPremiun/EspLines/Aimbot)
    if ((RageAimEnabled || MemoryAimEnabled) && localPlayer != 0) {
        bool isFiringNow = false;
        ReadZ(localPlayer + AimSilent1, isFiringNow);
        if (!isFiringNow && !ImGui::GetIO().WantCaptureMouse) {
            isFiringNow = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        }

        if (isFiringNow) {
            ImVec2 screenCenter(width * 0.5f, height * 0.5f);
            uint32_t bestEntity = 0;
            Vector3 bestAimWorld{};
            float bestCrossDist = AimbotFov;
            int maxCheck = (entitiesCount > 150) ? 150 : entitiesCount;

            for (int i = 0; i < maxCheck; ++i) {
                uint32_t entity = ReadEntityEntry(entities, i);
                if (entity == 0 || entity == localPlayer) continue;

                bool eDead = false, eTeam = false, eKnocked = false;
                ReadZ(entity + Player_IsDead, eDead);
                if (eDead) continue;

                if (SilentIgnoreKnocked) {
                    uint32_t shadowBase = 0;
                    if (ReadZ(entity + Player_ShadowBase, shadowBase) && shadowBase != 0) {
                        int pose = 0;
                        if (ReadZ(shadowBase + XPose, pose) && pose == 8) eKnocked = true;
                    }
                    if (eKnocked) continue;
                }

                uint32_t am = 0, av = 0, ad = 0;
                if (ReadZ(entity + AvatarManager, am) && am &&
                    ReadZ(am + Avatar, av) && av &&
                    ReadZ(av + Avatar_Data, ad) && ad) {
                    ReadZ(ad + Avatar_Data_IsTeam, eTeam);
                }
                if (eTeam && !ShowTeam) continue;

                uint32_t boneOff = (SilentHitbox == 2) ? Hip : (SilentHitbox == 1 ? Spine : Head);
                uint32_t bonePtr = 0;
                if (!ReadZ(entity + boneOff, bonePtr) || bonePtr == 0) {
                    if (!ReadZ(entity + Head, bonePtr) || bonePtr == 0) continue;
                }
                Vector3 boneWorld{};
                if (!GetNodePosition(bonePtr, boneWorld)) continue;
                if (boneWorld.x == 0.0f && boneWorld.y == 0.0f && boneWorld.z == 0.0f) continue;

                float dist3D = Vector3::Distance(mainPos, boneWorld);
                if (dist3D > AimMaxDistance) continue;

                ImVec2 pos2D = WorldToScreenImVec2(viewMatrix, boneWorld, width, height);
                if (pos2D.x < 5.0f || pos2D.y < 5.0f || pos2D.x > (float)width - 5.0f || pos2D.y > (float)height - 5.0f) continue;

                float dx = pos2D.x - screenCenter.x;
                float dy = pos2D.y - screenCenter.y;
                float screenDist = sqrtf(dx * dx + dy * dy);
                if (screenDist < bestCrossDist) {
                    bestCrossDist = screenDist;
                    bestEntity = entity;
                    bestAimWorld = boneWorld;
                }
            }

            if (bestEntity != 0) {
                if (RageAimEnabled && RageCollider != 0) {
                    uint32_t headCollider = 0;
                    if (ReadZ(bestEntity + RageCollider, headCollider) && headCollider != 0) {
                        constexpr uint32_t kLockedAimingCollider = 0x54;
                        for (int k = 0; k < 10; ++k) {
                            WriteZ<uint32_t>(bestEntity + kLockedAimingCollider, headCollider);
                        }
                    }
                }

                if (MemoryAimEnabled && AimRotation != 0) {
                    Vector3 aimPos = bestAimWorld;
                    if (SilentHitbox == 0) aimPos.y += 0.12f;

                    Vector3 fwd = Normalize(aimPos - mainPos);
                    Vector3 up{ 0.0f, 1.0f, 0.0f };
                    float dotFU = fwd.x * up.x + fwd.y * up.y + fwd.z * up.z;
                    if ((fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z) > 1e-10f && fabsf(1.0f - fabsf(dotFU)) > 1e-6f) {
                        Vector3 right = Normalize(Vector3{
                            up.y * fwd.z - up.z * fwd.y,
                            up.z * fwd.x - up.x * fwd.z,
                            up.x * fwd.y - up.y * fwd.x
                        });
                        Vector3 orthoUp{
                            fwd.y * right.z - fwd.z * right.y,
                            fwd.z * right.x - fwd.x * right.z,
                            fwd.x * right.y - fwd.y * right.x
                        };

                        struct Quat { float x, y, z, w; };
                        Quat q{};
                        float radicand = right.x + orthoUp.y + fwd.z;
                        if (radicand > 0.0f) {
                            q.w = sqrtf(1.0f + radicand) * 0.5f;
                            float recip = 1.0f / (4.0f * q.w);
                            q.x = (orthoUp.z - fwd.y) * recip;
                            q.y = (fwd.x - right.z) * recip;
                            q.z = (right.y - orthoUp.x) * recip;
                        } else if (right.x >= orthoUp.y && right.x >= fwd.z) {
                            q.x = sqrtf(1.0f + right.x - orthoUp.y - fwd.z) * 0.5f;
                            float recip = 1.0f / (4.0f * q.x);
                            q.w = (orthoUp.z - fwd.y) * recip;
                            q.z = (fwd.x + right.z) * recip;
                            q.y = (right.y + orthoUp.x) * recip;
                        } else if (orthoUp.y > fwd.z) {
                            q.y = sqrtf(1.0f - right.x + orthoUp.y - fwd.z) * 0.5f;
                            float recip = 1.0f / (4.0f * q.y);
                            q.z = (orthoUp.z + fwd.y) * recip;
                            q.w = (fwd.x - right.z) * recip;
                            q.x = (right.y + orthoUp.x) * recip;
                        } else {
                            q.z = sqrtf(1.0f - right.x - orthoUp.y + fwd.z) * 0.5f;
                            float recip = 1.0f / (4.0f * q.z);
                            q.y = (orthoUp.z + fwd.y) * recip;
                            q.x = (fwd.x + right.z) * recip;
                            q.w = (right.y - orthoUp.x) * recip;
                        }
                        if (MemoryAimSmooth > 1.05f) {
                            Quat cur{};
                            if (ReadZ(localPlayer + AimRotation, cur)) {
                                float dot = cur.x * q.x + cur.y * q.y + cur.z * q.z + cur.w * q.w;
                                if (dot < 0.0f) { q.x = -q.x; q.y = -q.y; q.z = -q.z; q.w = -q.w; }
                                float t = 1.0f / MemoryAimSmooth;
                                Quat bl{
                                    cur.x + (q.x - cur.x) * t,
                                    cur.y + (q.y - cur.y) * t,
                                    cur.z + (q.z - cur.z) * t,
                                    cur.w + (q.w - cur.w) * t
                                };
                                float n = sqrtf(bl.x * bl.x + bl.y * bl.y + bl.z * bl.z + bl.w * bl.w);
                                if (n > 1e-6f) {
                                    q = Quat{ bl.x / n, bl.y / n, bl.z / n, bl.w / n };
                                }
                            }
                        }
                        WriteZ<Quat>(localPlayer + AimRotation, q);
                    }
                }
            }
        }
    }

    static std::unordered_map<std::string, ImVec4> enemyColors;
    static std::vector<std::pair<std::string, int>> enemyList;
    std::unordered_map<uint32_t, Vector3> enemiesSunk;
    int Enemigos = 0;

    // ==============================================================================
    // 1. CACHÉ DE VENTANA (Optimización: buscar ventana 1 vez por frame, no por jugador)
    // ==============================================================================
    static HWND hwndEmu = nullptr;
    static RECT cachedClientRect, cachedWindowRect;
    static int cachedClientX = 0, cachedClientY = 0;
    static int cachedEmuW = 0, cachedEmuH = 0;

    if (!hwndEmu || !IsWindow(hwndEmu)) {
        hwndEmu = FindWindowA(NULL, "MSI App Player");
        if (!hwndEmu) hwndEmu = FindWindowA(NULL, "BlueStacks App Player");
        if (!hwndEmu) hwndEmu = RenderWindow;
    }
    if (hwndEmu) {
        GetClientRect(hwndEmu, &cachedClientRect);
        GetWindowRect(hwndEmu, &cachedWindowRect);
        cachedEmuW = cachedClientRect.right - cachedClientRect.left;
        cachedEmuH = cachedClientRect.bottom - cachedClientRect.top;
        cachedClientX = cachedWindowRect.left;
        cachedClientY = cachedWindowRect.top + (cachedWindowRect.bottom - cachedWindowRect.top - cachedEmuH);
    }

    float closestLineScreenDist = FLT_MAX;
    ImVec2 closestLineHeadPos = ImVec2(0, 0);

    for (uint32_t i = 0; i < entitiesCount; i++)
    {
        bool isDead = false;
        bool isVisible = false;
        bool isTeam = false;
        int ESPHealthInt = 0;

        uint32_t entry = entities + (i * 0x10);
        int hash = 0;
        ReadZ(entry + 0x0, hash);
        if (hash < 0) continue;

        uint32_t entity = 0;
        ReadZ(entry + 0x0C, entity);
        if (entity == 0 || entity == localPlayer) continue;

        // Lectura de Equipo (Arreglado el Shadowing de isTeam)
        uint32_t avatarManager, avatar, avatarData;
        if (!ReadZ(entity + AvatarManager, avatarManager) || avatarManager == 0) continue;
        if (!ReadZ(avatarManager + Avatar, avatar) || avatar == 0) continue;
        if (!ReadZ(avatar + Avatar_Data, avatarData) || avatarData == 0) continue;

        ReadZ(avatar + Avatar_IsVisible, isVisible);
        if (ReadZ(avatarData + Avatar_Data_IsTeam, isTeam)) {
            IsTeamVar = isTeam ? Bool3::True : Bool3::False;
        }

        ReadZ(entity + Player_IsDead, isDead);

        // Filtros
        if (ShowTeam == false && IsTeamVar == Bool3::True) continue;

        int NextMatch = -1;
        ReadZ(entity + WukongOrion, NextMatch);
        bool isWukongOrion = (NextMatch == 1 || NextMatch == 2);

        if (!ShowInvis && !isVisible && !isWukongOrion) continue;
        if (!ShowWukongOrion && isWukongOrion) continue;
        if (isDead) continue;

        // ==============================================================================
        // LECTURA PEREZOSA DE HUESOS: solo Head+Root primero; el resto solo si ESPBones ON
        // ==============================================================================
        auto readSingleBone = [&](uint32_t boneID, Vector3& dst) {
            uint32_t bone = 0;
            if (ReadZ(entity + boneID, bone) && bone != 0) {
                Vector3 temp{};
                if (GetNodePosition(bone, temp) && (temp.x != 0.f || temp.y != 0.f || temp.z != 0.f)) {
                    dst = temp;
                }
            }
        };

        readSingleBone((uint32_t)Head, bonePositions.Cabeza);
        readSingleBone((uint32_t)Root, bonePositions.Raiz);

        // Distancias y Posiciones en Pantalla (cull temprano antes de leer vida/otros huesos)
        float DistanceA = Vector3::Distance(mainPos, bonePositions.Cabeza);
        if (DistanceA > maxDistance) continue;

        auto headScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.Cabeza, width, height);
        auto bottomScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.Raiz, width, height);

        if (headScreenPos.x < 1 || headScreenPos.y < 1) continue;

        // Seguimiento directo para linea de cercania / FOV sin repetir un segundo bucle O(N)
        if ((ESPCercania || AimbotDrawFov) && !IsTeam && isVisible) {
            float dxC = headScreenPos.x - width * 0.5f;
            float dyC = headScreenPos.y - height * 0.5f;
            float distC = sqrtf(dxC * dxC + dyC * dyC);
            if (ESPCercania || distC <= AimbotFov) {
                if (distC < closestLineScreenDist) {
                    closestLineScreenDist = distC;
                    closestLineHeadPos = ImVec2(x + headScreenPos.x, y + headScreenPos.y);
                }
            }
        }

        bool isKnocked = false;
        if (ESPBones) {
            uint32_t shadowBase = 0;
            if (ReadZ(entity + Player_ShadowBase, shadowBase) && shadowBase != 0) {
                int xpose;
                if (ReadZ(shadowBase + XPose, xpose) && xpose == 8) {
                    isKnocked = true;
                }
            }
        }

        // Lectura única de Vida (Sirve para ESPHealth y ESPHealthMAX)
        if (ESPHealth || ESPHealthMAX) {
            uint32_t dataPool, poolObj, pool;
            if (ReadZ(entity + Player_Data, dataPool) &&
                ReadZ(dataPool + 0x8, poolObj) &&
                ReadZ(poolObj + 0x10, pool) &&
                ReadZ(pool + 0x10, ESPHealthInt)) {
                ESPHealthInt = std::clamp(ESPHealthInt, 0, 200);
            }
        }

        ImVec2 CuelloScreenPos{}, CaderaScreenPos{}, HombroDerechoScreenPos{}, HombroIzquierdoScreenPos{};
        ImVec2 CodoDerechoScreenPos{}, CodoIzquierdoScreenPos{}, ManoDerechaScreenPos{}, ManoIzquierdaScreenPos{};
        ImVec2 PieDerechoScreenPos{}, PieIzquierdoScreenPos{}, PantorrillaDerechaScreenPos{}, PantorrillaIzquierdaScreenPos{};

        if (ESPBones && !IsTeam && hwndEmu) {
            std::array<std::pair<uint32_t, Vector3*>, 12> extraBones = { {
                { (uint32_t)Spine, &bonePositions.Columna },
                { (uint32_t)Hip, &bonePositions.Cadera },
                { (uint32_t)LeftSholder, &bonePositions.HombroIzquierdo },
                { (uint32_t)LeftElbow, &bonePositions.CodoIzquierdo },
                { (uint32_t)LeftHand, &bonePositions.ManoIzquierda },
                { (uint32_t)RightSholder, &bonePositions.HombroDerecho },
                { (uint32_t)RightElbow, &bonePositions.CodoDerecho },
                { (uint32_t)RightHand, &bonePositions.ManoDerecha },
                { (uint32_t)LeftCalf, &bonePositions.PantorrillaIzquierda },
                { (uint32_t)LeftFoot, &bonePositions.PieIzquierdo },
                { (uint32_t)RightCalf, &bonePositions.PantorrillaDerecha },
                { (uint32_t)RightFoot, &bonePositions.PieDerecho }
            } };
            for (const auto& [boneID, bonePos] : extraBones) {
                readSingleBone(boneID, *bonePos);
            }
            CuelloScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.Columna, width, height);
            CaderaScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.Cadera, width, height);
            HombroDerechoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.HombroDerecho, width, height);
            HombroIzquierdoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.HombroIzquierdo, width, height);
            CodoDerechoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.CodoDerecho, width, height);
            CodoIzquierdoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.CodoIzquierdo, width, height);
            ManoDerechaScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.ManoDerecha, width, height);
            ManoIzquierdaScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.ManoIzquierda, width, height);
            PieDerechoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.PieDerecho, width, height);
            PieIzquierdoScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.PieIzquierdo, width, height);
            PantorrillaDerechaScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.PantorrillaDerecha, width, height);
            PantorrillaIzquierdaScreenPos = WorldToScreenImVec2(viewMatrix, bonePositions.PantorrillaIzquierda, width, height);
        }

        Vector2 PlayerPosHead = Vector2(x + headScreenPos.x, y + headScreenPos.y);
        Vector2 PlayerPosBott = Vector2(x + bottomScreenPos.x, y + bottomScreenPos.y);
        float CornerHeight = std::abs(PlayerPosHead.y - PlayerPosBott.y);
        float CornerWidth = CornerHeight * 0.65f;

        EspMode = true;

        // ==============================================================================
        // DIBUJADO DE FEATURES
        // ==============================================================================

        ImDrawList* bgDrawList = ImGui::GetBackgroundDrawList();
        ImDrawList* fgDrawList = ImGui::GetForegroundDrawList();

        if (EspLineZ && !IsTeam)
        {
            if (hwndEmu) {
                bgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);
                ImVec2 startPoint = ImVec2(cachedClientX + cachedEmuW / 2, cachedClientY);
                ImVec2 endPoint = ImVec2(x + headScreenPos.x, y + headScreenPos.y - 5);

                float time = (float)ImGui::GetTime();
                float pulse = 3.0f + 2.5f * sinf(time * 2.0f);
                float lineThick = lineThicknessBase + pulse * 0.05f;

                if (Shadow) {
                    ImU32 shadowColor = ImGui::ColorConvertFloat4ToU32(ImVec4(lineColorEnemy.x, lineColorEnemy.y, lineColorEnemy.z, 0.20f));
                    bgDrawList->AddLine(startPoint, endPoint, shadowColor, lineThick + 4.0f);
                    bgDrawList->AddLine(startPoint, endPoint, shadowColor, lineThick + 2.0f);
                }

                if (!rainbowMode) {
                    bgDrawList->AddLine(startPoint, endPoint, ImGui::GetColorU32(lineColorEnemy), lineThick);
                } else {
                    const int segments = 16;
                    for (int j = 0; j < segments; ++j) {
                        float t1 = j / (float)segments, t2 = (j + 1) / (float)segments;
                        ImVec2 p1 = ImVec2((1 - t1) * startPoint.x + t1 * endPoint.x, (1 - t1) * startPoint.y + t1 * endPoint.y);
                        ImVec2 p2 = ImVec2((1 - t2) * startPoint.x + t2 * endPoint.x, (1 - t2) * startPoint.y + t2 * endPoint.y);
                        ImU32 segColor = ImColor::HSV(fmodf(time * 0.3f + t1 * 0.5f, 1.0f), 0.8f, 1.0f);
                        bgDrawList->AddLine(p1, p2, segColor, lineThick);
                    }
                }
                bgDrawList->PopClipRect();
            }
        }

        if (ESPBones && !IsTeam && hwndEmu)
        {
            fgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);

            auto isValidPosition = [&](const ImVec2& pos) { return pos.x > 0 && pos.y > 0 && pos.x < cachedEmuW && pos.y < cachedEmuH; };
            auto isReasonableDistance = [&](const ImVec2& pos1, const ImVec2& pos2) {
                float dx = pos1.x - pos2.x, dy = pos1.y - pos2.y;
                return (dx * dx + dy * dy) < (500.0f * 500.0f);
                };

            float r = ((invisibleColor >> IM_COL32_R_SHIFT) & 0xFF) / 255.0f;
            float g = ((invisibleColor >> IM_COL32_G_SHIFT) & 0xFF) / 255.0f;
            float b = ((invisibleColor >> IM_COL32_B_SHIFT) & 0xFF) / 255.0f;
            float a = ((invisibleColor >> IM_COL32_A_SHIFT) & 0xFF) / 255.0f;

            ImVec4 boneColor = !isVisible ? ImVec4(r, g, b, a) :
                (isKnocked ? ImVec4(bonesColor) : rgbMode ? ImVec4(
                    0.5f * (1.0f + sin(2.0f * M_PI * 0.5f * getCurrentTime())),
                    0.5f * (1.0f + sin(2.0f * M_PI * 0.5f * getCurrentTime() + 2.0f * M_PI / 3.0f)),
                    0.5f * (1.0f + sin(2.0f * M_PI * 0.5f * getCurrentTime() + 4.0f * M_PI / 3.0f)), 1.0f) : bonesColor);

            std::array<std::pair<ImVec2, ImVec2>, 12> boneSegments = { {
                {headScreenPos, CuelloScreenPos}, {CuelloScreenPos, CaderaScreenPos},
                {CaderaScreenPos, PieDerechoScreenPos}, {PieDerechoScreenPos, PantorrillaDerechaScreenPos},
                {CaderaScreenPos, PieIzquierdoScreenPos}, {PieIzquierdoScreenPos, PantorrillaIzquierdaScreenPos},
                {CuelloScreenPos, HombroDerechoScreenPos}, {HombroDerechoScreenPos, CodoDerechoScreenPos},
                {CodoDerechoScreenPos, ManoDerechaScreenPos}, {CuelloScreenPos, HombroIzquierdoScreenPos},
                {HombroIzquierdoScreenPos, CodoIzquierdoScreenPos}, {CodoIzquierdoScreenPos, ManoIzquierdaScreenPos}
            } };

            for (const auto& segment : boneSegments) {
                ImVec2 start = { x + segment.first.x, y + segment.first.y };
                ImVec2 end = { x + segment.second.x, y + segment.second.y };
                if (isValidPosition(start) && isValidPosition(end) && isReasonableDistance(start, end)) {
                    fgDrawList->AddLine(start, end, ImColor(boneColor), 0.2f);
                }
            }
            fgDrawList->PopClipRect();
        }

        if (ESPBox && !IsTeam && hwndEmu)
        {
            fgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);
            float WBox = CornerWidth, HBox = CornerHeight * 1.2f;
            float XBox = PlayerPosHead.x - (WBox / 2), YBox = PlayerPosHead.y - (HBox * 0.15f);
            ImVec4 currentColor = isVisible ? ImVec4(boxColor) : ImVec4(lineColorTeam);
            ImU32 borderColU32 = IM_COL32(currentColor.x * 255, currentColor.y * 255, currentColor.z * 255, 255);

            if (ESPFillBox) {
                ImU32 colBottom = IM_COL32((int)(fillBoxColor.x * 255), (int)(fillBoxColor.y * 255), (int)(fillBoxColor.z * 255), 140);
                ImU32 colTop = IM_COL32(255, 255, 255, 60);
                fgDrawList->AddRectFilledMultiColor(ImVec2(XBox, YBox), ImVec2(XBox + WBox, YBox + HBox), colTop, colTop, colBottom, colBottom);
            }
            switch (SelectedESPBoxStyle) {
            case 1: fgDrawList->AddRect(ImVec2(XBox, YBox), ImVec2(XBox + WBox, YBox + HBox), borderColU32, 1.0f, 0, 0.8f); break;
            case 2: fgDrawList->AddRect(ImVec2(XBox, YBox), ImVec2(XBox + WBox, YBox + HBox), borderColU32, 0.0f, 0, 0.8f); break;
            case 3: {
                float lW = WBox / 4.0f, lH = HBox / 4.0f;
                fgDrawList->AddLine(ImVec2(XBox, YBox), ImVec2(XBox + lW, YBox), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox, YBox), ImVec2(XBox, YBox + lH), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox + WBox - lW, YBox), ImVec2(XBox + WBox, YBox), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox + WBox, YBox), ImVec2(XBox + WBox, YBox + lH), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox, YBox + HBox - lH), ImVec2(XBox, YBox + HBox), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox, YBox + HBox), ImVec2(XBox + lW, YBox + HBox), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox + WBox - lW, YBox + HBox), ImVec2(XBox + WBox, YBox + HBox), borderColU32, 0.8f);
                fgDrawList->AddLine(ImVec2(XBox + WBox, YBox + HBox - lH), ImVec2(XBox + WBox, YBox + HBox), borderColU32, 0.8f);
                break;
            }
            }
            fgDrawList->PopClipRect();
        }

        if ((EspWeaponsICON || EspWeaponsTex) && !IsTeam) {
            uint32_t weaponIDValue = zGetInfoW(entity);
            float scaleFactor = std::clamp(100.0f / (DistanceA + 100.0f), 0.2f, 0.7f);
            if (EspWeaponsICON) {
                const char* weaponIcon = zGetWIcon(weaponIDValue);
                ImVec2 weaponTextPos(x + headScreenPos.x, y + headScreenPos.y + (CornerHeight * scaleFactor * 1.4f) + 17.0f);
                ImU32 weaponColorFinal = !isVisible ? invisibleColor : ImGui::ColorConvertFloat4ToU32(WeaponsColor);
                zRenderWeapon(font::WeaponsIco, ImVec2(weaponTextPos.x - 6.0f, weaponTextPos.y), weaponColorFinal, false, 16, weaponIcon);
            }
            if (EspWeaponsTex) {
                auto weaponName = zGetWName(weaponIDValue);
                float dynamicFontSize = 14.0f * scaleFactor;
                ImU32 weaponTextColor = isVisible ? ImColor(WeaponsColor) : invisibleColor;
                ImVec2 textSize = ImGui::GetFont()->CalcTextSizeA(dynamicFontSize, FLT_MAX, 0.0f, weaponName);
                ImVec2 textPos(x + headScreenPos.x - (textSize.x / 2), y + headScreenPos.y + (CornerHeight * scaleFactor * 1.4f) + 9.0f);
                fgDrawList->AddText(ImGui::GetFont(), dynamicFontSize, textPos, weaponTextColor, weaponName);
            }
        }

        // Barras de vida (Unificadas)
        if (ESPHealth && !IsTeam && hwndEmu) {
            fgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);
            float WBox = CornerWidth, HBox = CornerHeight * 1.2f;
            float XBox = PlayerPosHead.x - (WBox / 2.0f), YBox = PlayerPosHead.y - (HBox * 0.15f);
            float vidaPorcentaje = std::clamp(ESPHealthInt / 200.0f, 0.0f, 1.0f);

            ImU32 colorU32 = vidaPorcentaje > 0.66f ? IM_COL32(0, 255, 0, 255) : (vidaPorcentaje > 0.33f ? IM_COL32(255, 165, 0, 255) : IM_COL32(255, 0, 0, 255));
            float barX = XBox - 4.0f, barY = YBox, filledHeight = HBox * vidaPorcentaje;

            fgDrawList->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + 2.0f, barY + HBox), IM_COL32(0, 0, 0, 150));
            fgDrawList->AddRectFilled(ImVec2(barX, barY + HBox - filledHeight), ImVec2(barX + 2.0f, barY + HBox), colorU32);

            if (glowMode) {
                float gY = barY + HBox - filledHeight;
                fgDrawList->AddRectFilled(ImVec2(barX - 1, gY - 1), ImVec2(barX + 3, barY + HBox + 1), (colorU32 & 0x00FFFFFF) | (0x60 << 24), 2.0f);
                fgDrawList->AddRectFilled(ImVec2(barX - 2, gY - 2), ImVec2(barX + 4, barY + HBox + 2), (colorU32 & 0x00FFFFFF) | (0x30 << 24), 3.0f);
                fgDrawList->AddRectFilled(ImVec2(barX - 3, gY - 3), ImVec2(barX + 5, barY + HBox + 3), (colorU32 & 0x00FFFFFF) | (0x15 << 24), 4.0f);
            }
            fgDrawList->PopClipRect();
        }

        if (ESPHealthMAX && !IsTeam && hwndEmu && ESPHealthInt > 0) {
            fgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);
            float scaleFactor = std::clamp(100.0f / (DistanceA + 100.0f), 0.2f, 0.7f);
            float WBox = CornerWidth * scaleFactor, HBox = CornerHeight * scaleFactor * 1.4f;
            float barX = PlayerPosHead.x - (WBox / 2.0f), barY = PlayerPosHead.y + HBox + 3.0f;
            float vidaPorcentaje = std::clamp(ESPHealthInt / 200.0f, 0.0f, 1.0f);

            ImU32 colorU32 = vidaPorcentaje > 0.66f ? IM_COL32(0, 255, 0, 255) : (vidaPorcentaje > 0.33f ? IM_COL32(255, 165, 0, 255) : IM_COL32(255, 0, 0, 255));
            float filledWidth = WBox * vidaPorcentaje;

            fgDrawList->AddRectFilled({ barX, barY }, { barX + WBox, barY + 2.0f }, IM_COL32(0, 0, 0, 255), 0.5f);
            if (glowMode) {
                fgDrawList->AddRectFilled({ barX - 2, barY - 2 }, { barX + filledWidth + 2, barY + 4 }, (colorU32 & 0x00FFFFFF) | (0x60 << 24), 3.0f);
                fgDrawList->AddRectFilled({ barX - 4, barY - 4 }, { barX + filledWidth + 4, barY + 6 }, (colorU32 & 0x00FFFFFF) | (0x30 << 24), 4.0f);
            }
            fgDrawList->AddRectFilled({ barX, barY }, { barX + filledWidth, barY + 2.0f }, colorU32, 0.5f);
            fgDrawList->PopClipRect();
        }

        // Punto ESP (Esqueleto local) - Arreglado para que se actualice en tiempo real
        if (PuntoESP) {
            auto GetLocalBone = [&](uint32_t id) { return GetBonePos(localPlayer, id); };
            auto W2S = [&](Vector3 world) {
                ImVec2 s = WorldToScreenImVec2(viewMatrix, world, width, height);
                return ImVec2(x + s.x, y + s.y);
                };
            ImVec2 sHead = W2S(GetLocalBone((uint32_t)Head)), sCuello = W2S(GetLocalBone((uint32_t)Spine)), sCadera = W2S(GetLocalBone((uint32_t)Hip));
            ImVec2 sPieD = W2S(GetLocalBone((uint32_t)RightFoot)), sPieI = W2S(GetLocalBone((uint32_t)LeftFoot));
            ImVec2 sHomD = W2S(GetLocalBone((uint32_t)RightSholder)), sCodD = W2S(GetLocalBone((uint32_t)RightElbow)), sManD = W2S(GetLocalBone((uint32_t)RightHand));
            ImVec2 sHomI = W2S(GetLocalBone((uint32_t)LeftSholder)), sCodI = W2S(GetLocalBone((uint32_t)LeftElbow)), sManI = W2S(GetLocalBone((uint32_t)LeftHand));

            std::array<std::pair<ImVec2, ImVec2>, 10> skeleton = { {
                {sHead, sCuello}, {sCuello, sCadera}, {sCadera, sPieD}, {sCadera, sPieI},
                {sCuello, sHomD}, {sHomD, sCodD}, {sCodD, sManD},
                {sCuello, sHomI}, {sHomI, sCodI}, {sCodI, sManI}
            } };
            for (const auto& line : skeleton) {
                fgDrawList->AddLine(line.first, line.second, IM_COL32(0, 0, 255, 200), 0.2f);
            }
        }

        // ==============================================================================
        // ESP Name (Glassmorphism)
        // ==============================================================================
        if (ESPNameZ && !IsTeam && hwndEmu) {
            fgDrawList->PushClipRect(ImVec2(cachedClientX, cachedClientY), ImVec2(cachedClientX + cachedEmuW, cachedClientY + cachedEmuH), true);

            static std::unordered_map<uint32_t, std::string> s_nameCache;
            if (s_nameCache.size() > 256) s_nameCache.clear();
            std::string styledName = "BOT-Training";
            uint32_t nameAddr = 0;
            if (ReadZ(entity + Player_Name, nameAddr) && nameAddr != 0) {
                auto itName = s_nameCache.find(nameAddr);
                if (itName != s_nameCache.end()) {
                    styledName = itName->second;
                } else {
                    std::string scannedName = ReadPlayerName(nameAddr);
                    if (!scannedName.empty()) {
                        styledName = scannedName;
                        s_nameCache[nameAddr] = styledName;
                    }
                }
            }

            std::string distStr = std::to_string((int)DistanceA) + "m";
            int randomValue = 35 + (entity % 66);
            std::string idNumberStr = std::to_string(randomValue);

            // --- NUEVA LÓGICA DE ESCALADO ---
            // Se achica más rápido a partir de los 50m. El mínimo ahora es 0.25f (25% del tamaño)
            float scaleFactor = std::clamp(100.0f / (DistanceA + 50.0f), 0.25f, 1.0f);

            // Reducimos la fuente base de 14.0f a 11.0f para que sea más compacto
            float fontSize = 11.0f * scaleFactor;

            ImVec2 nameSize = font::fuentezada->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, styledName.c_str());
            ImVec2 idSize = font::fuentezada->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, idNumberStr.c_str());
            ImVec2 distSize = font::fuentezada->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, distStr.c_str());

            // Márgenes más pequeños
            float paddingX = 3.0f * scaleFactor;
            float paddingY = 1.5f * scaleFactor;
            float gap = 1.5f * scaleFactor;
            float rounding = 3.0f * scaleFactor;

            auto GetColorFromNumber = [](int val) -> ImU32 {
                return IM_COL32((val * 37 + 23) % 256, (val * 73 + 11) % 256, (val * 91 + 5) % 256, 255);
                };
            ImU32 levelColor = GetColorFromNumber(randomValue);
            ImU32 bgGlass = IM_COL32(25, 25, 30, 80);
            ImU32 borderGlass = IM_COL32(255, 255, 255, 80);
            ImU32 textColor = IM_COL32(255, 255, 255, 240);

            float boxH = nameSize.y + (paddingY * 2);
            float idBoxW = idSize.x + (paddingX * 2);
            float distBoxW = distSize.x + (paddingX * 2);
            float nameBoxW = nameSize.x + (paddingX * 2);

            float totalWidth = idBoxW + gap + nameBoxW + gap + distBoxW;

            // Ajustamos la altura sobre la cabeza dependiendo del tamaño
            ImVec2 startPos(x + headScreenPos.x - totalWidth / 2, y + headScreenPos.y - (22.0f * scaleFactor));

            ImVec2 idMin = startPos;
            ImVec2 idMax = ImVec2(idMin.x + idBoxW, idMin.y + boxH);
            ImVec2 nameMin = ImVec2(idMax.x + gap, startPos.y);
            ImVec2 nameMax = ImVec2(nameMin.x + nameBoxW, startPos.y + boxH);
            ImVec2 distMin = ImVec2(nameMax.x + gap, startPos.y);
            ImVec2 distMax = ImVec2(distMin.x + distBoxW, startPos.y + boxH);

            // Glow más sutil
            float glowPad = 1.5f * scaleFactor;
            ImU32 glowGlass = IM_COL32(255, 255, 255, 25);

            // Glow
            fgDrawList->AddRectFilled(ImVec2(nameMin.x - glowPad, nameMin.y - glowPad), ImVec2(nameMax.x + glowPad, nameMax.y + glowPad), glowGlass, rounding + 2);
            fgDrawList->AddRectFilled(ImVec2(distMin.x - glowPad, distMin.y - glowPad), ImVec2(distMax.x + glowPad, distMax.y + glowPad), glowGlass, rounding + 2);
            fgDrawList->AddRectFilled(ImVec2(idMin.x - glowPad, idMin.y - glowPad), ImVec2(idMax.x + glowPad, idMax.y + glowPad), (levelColor & 0x00FFFFFF) | (0x40 << 24), rounding + 2);

            // Cajas
            ImU32 levelGlass = (levelColor & 0x00FFFFFF) | (180 << 24);
            fgDrawList->AddRectFilled(idMin, idMax, levelGlass, rounding);
            fgDrawList->AddRect(idMin, idMax, borderGlass, rounding, 0, 1.0f * scaleFactor);

            fgDrawList->AddRectFilled(nameMin, nameMax, bgGlass, rounding);
            fgDrawList->AddRect(nameMin, nameMax, borderGlass, rounding, 0, 1.0f * scaleFactor);

            fgDrawList->AddRectFilled(distMin, distMax, bgGlass, rounding);
            fgDrawList->AddRect(distMin, distMax, borderGlass, rounding, 0, 1.0f * scaleFactor);

            // Textos
            fgDrawList->AddText(font::fuentezada, fontSize, ImVec2(idMin.x + paddingX, idMin.y + paddingY), textColor, idNumberStr.c_str());
            fgDrawList->AddText(font::fuentezada, fontSize, ImVec2(nameMin.x + paddingX, nameMin.y + paddingY), textColor, styledName.c_str());
            fgDrawList->AddText(font::fuentezada, fontSize, ImVec2(distMin.x + paddingX, distMin.y + paddingY), textColor, distStr.c_str());

            fgDrawList->PopClipRect();
        }
    }

    if ((ESPCercania || AimbotDrawFov) && closestLineScreenDist < FLT_MAX) {
        ImGui::GetBackgroundDrawList()->AddLine(ImVec2(x + width * 0.5f, y + height * 0.5f), closestLineHeadPos, ImColor(lineaverdexdddd), 0.8f);
    }



        if (ShowFov)
        {
            RECT rect;
            GetWindowRect(hwndEmul, &rect);
            int x = rect.left;
            int y = rect.top;
            int width = rect.right - rect.left;
            int height = rect.bottom - rect.top;
            ImVec2 fovCenter = ImVec2(x + width / 2, y + height / 2);
            ImDrawList* draw = ImGui::GetBackgroundDrawList();
            draw->PushClipRect(ImVec2(x, y), ImVec2(x + width, y + height), true);
            if (rgbMode) {
                DrawAnimatedRainbowFOVWithGlow(fovCenter, FovAll, 1.f, 0.f, 100, 0.0f);
            }
            else {
                ImU32 color = ImGui::GetColorU32(ColorFov);
                draw->AddCircle(fovCenter, FovAll, color, 100, 1.f);
            }

            const char* titleText = cheat_name;
            ImVec2 textSize = ImGui::CalcTextSize(titleText);
            ImVec2 textPos = ImVec2(fovCenter.x - textSize.x / 2.0f, fovCenter.y - FovAll - textSize.y - 8.0f);
            ImU32 outlineColor = IM_COL32(0, 0, 0, 255);
            ImU32 textColor = IM_COL32(255, 255, 255, 255);
            for (int ox = -1; ox <= 1; ++ox) for (int oy = -1; oy <= 1; ++oy) if (ox != 0 || oy != 0) draw->AddText(ImVec2(textPos.x + ox, textPos.y + oy), outlineColor, titleText);
            draw->AddText(textPos, textColor, titleText);
            draw->PopClipRect();

        }


        if (ScopeOffset && !IsTeam)
        {
            static HWND hwndEmulator = nullptr;
            if (!hwndEmulator || !IsWindow(hwndEmulator)) { hwndEmulator = FindRenderWindow(); }
            if (!hwndEmulator) return; RECT clientRect; POINT screenPos = { 0, 0 };
            GetClientRect(hwndEmulator, &clientRect); ClientToScreen(hwndEmulator, &screenPos);
            int emulatorWidth = clientRect.right; int emulatorHeight = clientRect.bottom;
            int clientX = screenPos.x; int clientY = screenPos.y;
            auto drawList = ImGui::GetForegroundDrawList();
            ImVec2 screenCenter(emulatorWidth / 2.0f, emulatorHeight / 2.0f);
            ImVec2 adjustedScreenCenter = ImVec2(clientX + screenCenter.x, clientY + screenCenter.y);
            float closestDistance = FLT_MAX; ImVec2 bestTargetPos = ImVec2(0, 0);
            Vector3 bestBoneWorld; bool targetInFov = false;
            for (int i = 0; i < entitiesCount; ++i) {
                uint32_t entity = ReadEntityEntry(entities, i);
                if (entity == 0 || entity == localPlayer) continue;
                bool isVisible = false, isTeam = false, isDead = false, isKnocked = false;
                uint32_t avatarManager, avatar, avatarData;
                if (ReadZ(entity + AvatarManager, avatarManager) &&
                    ReadZ(avatarManager + Avatar, avatar) &&
                    ReadZ(avatar + Avatar_Data, avatarData)) {
                    ReadZ(avatar + Avatar_IsVisible, isVisible);
                    ReadZ(avatarData + Avatar_Data_IsTeam, isTeam);
                }
                ReadZ(entity + Player_IsDead, isDead);
                uint32_t shadowBase = 0;
                if (ReadZ(entity + Player_ShadowBase, shadowBase) && shadowBase != 0) {
                    int pose; if (ReadZ(shadowBase + XPose, pose) && pose == 8)isKnocked = true;
                }
                if (isKnocked || isDead || !isVisible || isTeam) continue;
                uint32_t selectedBone; Vector3 bonePos;
                if (!ReadZ(entity + Hip, selectedBone)) continue;
                if (!GetNodePosition(selectedBone, bonePos)) continue;
                float distanceToPlayer = Vector3::Distance(mainPos, bonePos);
                if (distanceToPlayer > DistanceRotation) continue;
                ImVec2 targetPos = WorldToScreenImVec2(viewMatrix, bonePos, emulatorWidth, emulatorHeight);
                bool isOnScreen = targetPos.x > 0 && targetPos.y > 0 && targetPos.x < emulatorWidth && targetPos.y < emulatorHeight;
                if (!isOnScreen) continue; float dx = targetPos.x - screenCenter.x; float dy = targetPos.y - screenCenter.y;
                float distanceToCrosshair = sqrtf(dx * dx + dy * dy);
                bool isInsideFov = (distanceToCrosshair <= FovAll);
                if (isInsideFov) {
                    targetInFov = true;
                    if (distanceToCrosshair < closestDistance) {
                        closestDistance = distanceToCrosshair;
                        bestTargetPos = ImVec2(clientX + targetPos.x, clientY + targetPos.y);
                        bestBoneWorld = bonePos;
                    }
                }
            }

            if (targetInFov && closestDistance < FLT_MAX)
            {
                drawList->AddLine(adjustedScreenCenter, bestTargetPos, ImColor(lineaverdexdddd), 1.5f);
            }
            bool isFiring = false;
            ReadZ(localPlayer + isFiringOffset, isFiring);
            static std::chrono::steady_clock::time_point aimingStartTime;
            static bool wasAiming = false; static bool isActuallyFiring = false;
            if (isFiring && !wasAiming) { aimingStartTime = std::chrono::steady_clock::now(); wasAiming = true; isActuallyFiring = false; }
            else if (!isFiring) { wasAiming = false; isActuallyFiring = false; }
            else if (wasAiming && isFiring) {
                auto now = std::chrono::steady_clock::now(); auto aimingDuration = std::chrono::duration_cast<std::chrono::milliseconds>(now - aimingStartTime).count();
                if (aimingDuration > 150) { isActuallyFiring = true; }
            }
            if (isActuallyFiring && targetInFov && closestDistance < FLT_MAX)
            {
                auto aimRotation = AimBZv2::GetRotationToLocation(bestBoneWorld, 0.0f, mainPos); WriteZ(localPlayer + AimRotation, aimRotation);
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
        if (TeleportMarkk && !IsTeam)
        {
            uint32_t localRootBonePtr;
            if (!ReadZ(localPlayer + Root, localRootBonePtr))
                return;
            uint32_t baseGameFacade;
            if (!ReadZ(Il2Cpp + InitBase, baseGameFacade) || baseGameFacade == 0)
                return;
            uint32_t gameFacadePtr;
            if (!ReadZ(baseGameFacade, gameFacadePtr) || gameFacadePtr == 0)
                return;
            uint32_t staticGameFacade;
            if (!ReadZ(gameFacadePtr + StaticClass, staticGameFacade) || staticGameFacade == 0)
                return;
            uint32_t _1;
            ReadZ(staticGameFacade, _1);
            uint32_t _2;
            ReadZ(_1 + 0x8, _2);
            uint32_t _3;
            ReadZ(_2 + 0x1E4, _3);
            uint32_t _4;
            ReadZ(_3 + 0x50, _4);
            uint32_t _5;
            ReadZ(_4 + 0x88, _5);
            Vector3 markPos;
            if (!ReadZ(_5 + 0x54, markPos))
                return;
            if (markPos.x == 0 && markPos.y == 0 && markPos.z == 0)
                return;
            uint32_t localTransformValue;
            if (!ReadZ(localRootBonePtr + 0x8, localTransformValue))
                return;
            uint32_t localTransformObjPtr;
            if (!ReadZ(localTransformValue + 0x8, localTransformObjPtr))
                return;
            uint32_t localMatrixValue;
            if (!ReadZ(localTransformObjPtr + 0x20, localMatrixValue))
                return;
            Vector3 currentPos;
            if (!GetNodePosition(localRootBonePtr, currentPos))
                return;
            if (IgnoreAlture)
            {
                markPos.y = currentPos.y;
            }
            WriteZ<Vector3>(localMatrixValue + 0x60, markPos);
        }

        if (TpBaseCheck && !IsTeam)
        {
            float closestDistance = FLT_MAX;
            uint32_t bestEnemy = 0;
            Vector3 bestEnemyPos;
            uint32_t localRootBonePtr;
            if (ReadZ(localPlayer + Root, localRootBonePtr))
            {
                Vector3 localRootPos;
                if (GetNodePosition(localRootBonePtr, localRootPos))
                {
                    uint32_t entity = ReadEntityEntry(entities, 0);
                    if (entity != 0)
                    {
                        bool isDead = false;
                        if (ReadZ(entity + Player_IsDead, isDead) && !isDead)
                        {
                            uint32_t targetBoneOffset;
                            if (TpSelection == 0) targetBoneOffset = Head;
                            else if (TpSelection == 1) targetBoneOffset = Spine;
                            else if (TpSelection == 2) targetBoneOffset = Root;
                            uint32_t enemyTargetBonePtr;
                            if (ReadZ(entity + targetBoneOffset, enemyTargetBonePtr))
                            {
                                Vector3 enemyPos;
                                if (GetNodePosition(enemyTargetBonePtr, enemyPos))
                                {
                                    float playerDistance = Vector3::Distance(localRootPos, enemyPos);

                                    if (playerDistance <= TpDistance && playerDistance < closestDistance)
                                    {
                                        closestDistance = playerDistance;
                                        bestEnemy = entity;
                                        bestEnemyPos = enemyPos;
                                    }
                                }
                            }
                        }
                    }
                    if (bestEnemy != 0)
                    {
                        uint32_t localTransformValue;
                        if (ReadZ(localRootBonePtr + 0x8, localTransformValue))
                        {
                            uint32_t localTransformObjPtr;
                            if (ReadZ(localTransformValue + 0x8, localTransformObjPtr))
                            {
                                uint32_t localMatrixValue;
                                if (ReadZ(localTransformObjPtr + 0x20, localMatrixValue))
                                {
                                    WriteZ<Vector3>(localMatrixValue + 0x60, bestEnemyPos);
                                }
                            }
                        }
                    }
                }
            }
        }

        if (TeleportBase && !IsTeam) {
            float closestDistance = FLT_MAX;
            uint32_t bestEnemy = 0;
            Vector3 bestEnemyPos;
            uint32_t localRootBonePtr;
            detectedPlayers.clear();
            if (ReadZ(localPlayer + Root, localRootBonePtr)) {
                Vector3 localRootPos;
                if (GetNodePosition(localRootBonePtr, localRootPos)) {
                    for (int i = 0; i < entitiesCount; i++) {
                        uint32_t entity = ReadEntityEntry(entities, i);
                        if (entity == 0) continue;
                        if (entity == localPlayer) continue;
                        bool isDead = false;
                        if (!ReadZ(entity + Player_IsDead, isDead) || isDead) continue;
                        uint32_t enemyRootBonePtr;
                        if (ReadZ(entity + Root, enemyRootBonePtr)) {
                            Vector3 enemyPos;
                            if (GetNodePosition(enemyRootBonePtr, enemyPos)) {
                                float playerDistance = Vector3::Distance(localRootPos, enemyPos);
                                std::string currentName = "Unknown";
                                uint32_t nameAddr;
                                if (ReadZ(entity + Player_Name, nameAddr)) {
                                    currentName = ReadPlayerName(nameAddr);
                                    if (currentName.empty()) currentName = "Unknown";
                                }
                                if (detectedPlayers.size() < 10) {
                                    detectedPlayers.push_back({ entity, currentName, playerDistance });
                                }
                                if (selectedEntity != 0) {
                                    if (entity == selectedEntity) {
                                        bestEnemy = entity;
                                        bestEnemyPos = enemyPos;
                                        selectedDist = playerDistance;
                                    }
                                }
                                else {
                                    if (playerDistance < closestDistance && playerDistance <= TpDistance) {
                                        closestDistance = playerDistance;
                                        bestEnemy = entity;
                                        bestEnemyPos = enemyPos;
                                    }
                                }
                            }
                        }
                    }
                    if (bestEnemy != 0) {
                        uint32_t localTransformValue;
                        if (ReadZ(localRootBonePtr + 0x8, localTransformValue)) {
                            uint32_t localTransformObjPtr;
                            if (ReadZ(localTransformValue + 0x8, localTransformObjPtr)) {
                                uint32_t localMatrixValue;
                                if (ReadZ(localTransformObjPtr + 0x20, localMatrixValue)) {
                                    WriteZ<Vector3>(localMatrixValue + 0x60, bestEnemyPos);
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bTeleportEnabled && SelectedTeleport != -1 && localPlayer != 0)
        {
            Vector3 teleportPos;
            switch (SelectedTeleport)
            {
            case 0:  teleportPos = { 663.7f, 75.2f, 76.3f }; break;     // Peak
            case 1:  teleportPos = { 217.8f, 11.9f, -102.2f }; break;   // Clock Tower
            case 2:  teleportPos = { 893.9f, 54.7f, 501.8f }; break;    // Mill
            case 3:  teleportPos = { -16.1f, -0.3f, 64.2f }; break;     // Hangar
            case 4:  teleportPos = { 1181.9f, 5.1f, -404.2f }; break;   // Sentosa
            case 5:  teleportPos = { -147.9f, 32.2f, 398.6f }; break;   // Observatory
            case 6:  teleportPos = { 652.4f, 24.9f, -272.3f }; break;   // Pochinok
            case 7:  teleportPos = { 417.1f, 10.8f, 506.6f }; break;    // Plantation
            case 8:  teleportPos = { 433.3f, 15.8f, -214.0f }; break;   // Factory
            case 9:  teleportPos = { 729.8f, 17.1f, 543.3f }; break;    // Riverside
            case 10: teleportPos = { 65.0f, 9.8f, 656.5f }; break;      // Bullseye
            case 11: teleportPos = { -18.584f, 8.401f, 521.036f }; break;// Graveyard
            case 12: teleportPos = { 434.738f, 18.997f, 198.089f }; break;// Bimasakti Strip
            case 13: teleportPos = { 174.9f, 1.9f, 370.1f }; break;     // Katulistiwa
            case 14: teleportPos = { 949.6f, 19.9f, -42.2f }; break;    // Kota Tua
            case 15: teleportPos = { 516.8f, 24.7f, -535.1f }; break;   // Mars Electric
            case 16: teleportPos = { 1297.6f, -0.0f, 84.8f }; break;    // Cape Town
            case 17: teleportPos = { 293.496f, 9.229f, 738.235f }; break;// Shipyard
            case 18: teleportPos = { 1119.7f, 17.7f, 292.0f }; break;   // Keraton
            case 19: teleportPos = { -150.547f, -13.588f, -289.385f }; break; // Rim Nam
            default: bTeleportEnabled = false; break; // Seguridad
            }

            if (bTeleportEnabled)
            {
                uint32_t localRootBonePtr;
                if (ReadZ(localPlayer + Root, localRootBonePtr))
                {
                    uint32_t localTransformValue;
                    if (ReadZ(localRootBonePtr + 0x8, localTransformValue))
                    {
                        uint32_t localTransformObjPtr;
                        if (ReadZ(localTransformValue + 0x8, localTransformObjPtr))
                        {
                            uint32_t localMatrixValue;
                            if (ReadZ(localTransformObjPtr + 0x20, localMatrixValue))
                            {
                                WriteZ<Vector3>(localMatrixValue + 0x60, teleportPos);
                                bTeleportEnabled = false;
                            }
                        }
                    }
                }
            }
        }
       

        if (UpCheck && !IsTeam)
        {
            uintptr_t bestTarget = 0;
            float closestDistance = FLT_MAX;
            {
                uint32_t entry = entities;

                int hash = 0;
                ReadZ(entry + 0x0, hash);
                if (hash < 0) return;

                uint32_t entity = 0;
                ReadZ(entry + 0x0C, entity);
                if (entity == 0) return;
                if (entity == localPlayer) return;

                bool isDead = false;
                if (ReadZ(entity + Player_IsDead, isDead) && isDead) return;
                bool isKnocked = false;
                uint32_t shadowBase;
                if (ReadZ(entity + Player_ShadowBase, shadowBase) && shadowBase)
                {
                    int xpose;
                    if (ReadZ(shadowBase + XPose, xpose) && xpose == 8) isKnocked = true;
                }
                if (isKnocked) return;
                uint32_t enemyRootBonePtr;
                if (!ReadZ(entity + Root, enemyRootBonePtr)) return;
                Vector3 enemyRootPos;
                if (!GetNodePosition(enemyRootBonePtr, enemyRootPos)) return;
                float playerDistance = Vector3::Distance(mainPos, enemyRootPos);
                if (playerDistance > 100.0f) return;
                if (playerDistance < closestDistance)
                {
                    closestDistance = playerDistance;
                    bestTarget = entity;
                }
            }
            if (bestTarget != 0)
            {
                uint32_t enemyRootBonePtr;
                if (ReadZ(bestTarget + Root, enemyRootBonePtr))
                {
                    uint32_t enemyTransformValue;
                    if (ReadZ(enemyRootBonePtr + 0x8, enemyTransformValue))
                    {
                        uint32_t enemyTransformObjPtr;
                        if (ReadZ(enemyTransformValue + 0x8, enemyTransformObjPtr))
                        {
                            uint32_t enemyMatrixValue;
                            if (ReadZ(enemyTransformObjPtr + 0x20, enemyMatrixValue))
                            {
                                Vector3 currentPos;
                                if (ReadZ<Vector3>(enemyMatrixValue + 0x60, currentPos))
                                {
                                    Vector3 upPos = currentPos + Vector3(0, UpX, 0);
                                    float targetHeight = mainPos.y + UpX;
                                    float deltaY = currentPos.y - mainPos.y;

                                    if (deltaY < (UpX * 0.2f))
                                    {
                                        Vector3 newPos = currentPos;
                                        newPos.y = mainPos.y + UpX;
                                        WriteZ<Vector3>(enemyMatrixValue + 0x60, newPos);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (enemyTeleport && !IsTeam)
        {
            float closestDistance = FLT_MAX;
            uint32_t bestEnemy = 4;
            Vector3 localRootPos;
            uint32_t localRootBonePtr;
            if (ReadZ(localPlayer + Root, localRootBonePtr) && GetNodePosition(localRootBonePtr, localRootPos))
            {
                uint32_t localHeadBonePtr;
                Vector3 localHeadPos;

                if (ReadZ(localPlayer + Head, localHeadBonePtr) && GetNodePosition(localHeadBonePtr, localHeadPos))
                {
                    Vector3 forwardDir = Vector3::Normalized(Vector3(localHeadPos.x, 0, localHeadPos.z) - Vector3(localRootPos.x, 0, localRootPos.z));
                    Vector3 rightDir = Vector3::Normalized(Vector3(forwardDir.z, 0, -forwardDir.x));
                    Vector3 offsetPos = localRootPos + forwardDir * enemydistancechupa + rightDir * enemysidechupa;
                    uint32_t entity = ReadEntityEntry(entities, 0);
                    if (!entity) return;
                    bool isDead = false;
                    if (!ReadZ(entity + Player_IsDead, isDead) || isDead) return;
                    uint32_t enemyRootBonePtr;
                    if (ReadZ(entity + Root, enemyRootBonePtr))
                    {
                        Vector3 enemyPos;
                        if (GetNodePosition(enemyRootBonePtr, enemyPos))
                        {
                            float playerDistance = Vector3::Distance(localRootPos, enemyPos);
                            if (playerDistance > enemyplayerdistance) return;

                            if (playerDistance < closestDistance)
                            {
                                closestDistance = playerDistance;
                                bestEnemy = entity;
                            }
                        }
                    }
                    static Vector3 lastOffsetPos = Vector3::Zero();
                    if (bestEnemy != 0)
                    {
                        uint32_t enemyRootBonePtr = 0;
                        if (ReadZ(bestEnemy + Root, enemyRootBonePtr) && enemyRootBonePtr != 0)
                        {
                            uint32_t enemyTransformValue = 0;
                            if (ReadZ(enemyRootBonePtr + 0x8, enemyTransformValue) && enemyTransformValue != 0)
                            {
                                uint32_t enemyTransformObjPtr = 0;
                                if (ReadZ(enemyTransformValue + 0x8, enemyTransformObjPtr) && enemyTransformObjPtr != 0)
                                {
                                    uint32_t enemyMatrixValue = 0;
                                    if (ReadZ(enemyTransformObjPtr + 0x20, enemyMatrixValue) && enemyMatrixValue != 0)
                                    {
                                        Vector3 currentPos;
                                        if (ReadZ<Vector3>(enemyMatrixValue + 0x60, currentPos))
                                        {
                                            if (Vector3::Distance(currentPos, offsetPos) > 0.01f)
                                            {
                                                WriteZ<Vector3>(enemyMatrixValue + 0x60, offsetPos);
                                                lastOffsetPos = offsetPos;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }



        if (UnderPlayerrr)
        {
            uint32_t localRootBonePtr;
            Vector3 localRootPos;

            
            if (ReadZ(localPlayer + Root, localRootBonePtr) && GetNodePosition(localRootBonePtr, localRootPos))
            {
                uint32_t localHeadBonePtr;
                Vector3 localHeadPos;

                if (ReadZ(localPlayer + Head, localHeadBonePtr) && GetNodePosition(localHeadBonePtr, localHeadPos))
                {
                   
                    Vector3 forwardDir = Vector3::Normalized(Vector3(localHeadPos.x, 0, localHeadPos.z) - Vector3(localRootPos.x, 0, localRootPos.z));
                    Vector3 rightDir = Vector3::Normalized(Vector3(forwardDir.x, 0, -forwardDir.x));

                   
                    float teleportDownDistance = 0.7f;
                    static bool isFrozen = false;
                    static Vector3 frozenPos = Vector3::Zero();

                    float t1s;
                    float t2s;
                  
                    uint32_t t1 = 0, t2 = 0, matrixPtr = 0;
                    if (!ReadZ(localRootBonePtr + 0x8, t1) || t1s == 0) return;
                    if (!ReadZ(t1 + 0x8, t2) || t2s == 0) return;
                    if (!ReadZ(t2 + 0x20, matrixPtr) || matrixPtr == 0) return;

                
                    Vector3 currentPos;
                    if (!ReadZ<Vector3>(matrixPtr + 0x60, currentPos)) return;

                    if (!isFrozen)
                    {
                        
                        Vector3 newPos = currentPos;
                        newPos.y -= teleportDownDistance;

                       
                        for (int i = 0; i < 50; i++)
                        {
                            WriteZ<Vector3>(matrixPtr + 0x60, newPos);
                            std::this_thread::sleep_for(std::chrono::milliseconds(1));
                        }

                        frozenPos = newPos;
                        isFrozen = true;
                    }
                    else
                    {
                      
                        Vector3 posNow;
                        if (ReadZ<Vector3>(matrixPtr + 0x60, posNow))
                        {
                            float delta = Vector3::Distance(posNow, frozenPos);
                            if (delta > 0.5f)
                            {
                                isFrozen = false;
                                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                                return;
                            }
                        }

                       
                        WriteZ<Vector3>(matrixPtr + 0x60, frozenPos);
                    }
                }
            }
        }

        
        static float visualRotation = 0.0f;

        if (SpringHack && localPlayer != 0)
        {
            uint32_t localRootBonePtr;
            if (ReadZ(localPlayer + Root, localRootBonePtr))
            {
                uint32_t localTransformValue;
                if (ReadZ(localRootBonePtr + 0x8, localTransformValue))
                {
                    uint32_t localTransformObjPtr;
                    if (ReadZ(localTransformValue + 0x8, localTransformObjPtr))
                    {
                        uint32_t localMatrixValue;
                        if (ReadZ(localTransformObjPtr + 0x20, localMatrixValue))
                        {
                            
                            visualRotation += 40.0f;
                            if (visualRotation > 360.0f) visualRotation = 0.0f;

                         
                            float rad = visualRotation * (3.14159265f / 180.0f);

                           
                            Vector4 rot;
                            rot.x = 0;              // No inclinación lateral
                            rot.y = sinf(rad / 2);  // Giro sobre el eje Y
                            rot.z = 0;              // No inclinación frontal
                            rot.w = cosf(rad / 2);  // Componente escalar

                           
                            WriteZ<Vector4>(localMatrixValue + 0x70, rot);
                        }
                    }
                }
            }
        }

        float newspeedcaida = 25.0f;
        if (caidarapida) {
            uint32_t playerAttributes = 0;
            if (ReadZ(localPlayer + LocalPlayerAttributes, playerAttributes) && playerAttributes != 0)
            {
                WriteZ<float>(playerAttributes + 0x15C, newspeedcaida);
                WriteZ<float>(playerAttributes + 0x160, newspeedcaida);
            }
        }

        // --- Vision Hack ---
        if (VisionHack)
        {
            uint32_t followCamera = 0;
            if (ReadZ(localPlayer + FollowCamera, followCamera) && followCamera != 0)
            {
                WriteZ<float>(followCamera + 0x44, VisionSlider);
            }
        }

        if (InfiniteBullents) {
            uint32_t weapon = 0;
            if (ReadZ(localPlayer + Weapon, weapon) && weapon != 0)
            {
                WriteZ(weapon + AmmoOffs, InfinitySliders);
            }
        }

        static bool wasNoReloadActive = false;
        if (noreloadpro) {
            uint32_t reloadPtr = 0;
            if (ReadZ(localPlayer + LocalPlayerAttributes, reloadPtr) && reloadPtr != 0) {
                WriteZ<bool>(reloadPtr + NoReloadOffset, true);
                wasNoReloadActive = true;
            }
        } else if (wasNoReloadActive) {
            uint32_t reloadPtr = 0;
            if (ReadZ(localPlayer + LocalPlayerAttributes, reloadPtr) && reloadPtr != 0) {
                WriteZ<bool>(reloadPtr + NoReloadOffset, false);
            }
            wasNoReloadActive = false;
        }

        if (MedikitFast)
        {
            uint32_t XDE = 0;
            if (ReadZ(localPlayer + MedikitOffset, XDE) && XDE)
            {
                WriteZ<float>(XDE + 0x60, velocidadmedikit < 0.75f ? 0.75f : velocidadmedikit);
            }
        }

        // Cámara / iPad View (FollowCamera + Cam_BackOffset = 0x4C / Cam_FOVOffset = 0x50)
        {
            static bool wasIpadActive = false;
            static float origBackOffset = 0.0f;
            static float origFovOffset = 0.0f;
            if (IPadViewEnabled) {
                uint32_t followCam = 0;
                if (ReadZ(localPlayer + FollowCamera, followCam) && followCam > 0x10000) {
                    if (!wasIpadActive) {
                        ReadZ(followCam + 0x4C, origBackOffset);
                        ReadZ(followCam + 0x50, origFovOffset);
                        wasIpadActive = true;
                    }
                    WriteZ<float>(followCam + 0x4C, origBackOffset + IPadViewBack);
                    WriteZ<float>(followCam + 0x50, origFovOffset + IPadViewFov);
                }
            } else if (wasIpadActive) {
                uint32_t followCam = 0;
                if (ReadZ(localPlayer + FollowCamera, followCam) && followCam > 0x10000) {
                    WriteZ<float>(followCam + 0x4C, origBackOffset);
                    WriteZ<float>(followCam + 0x50, origFovOffset);
                }
                wasIpadActive = false;
            }
        }

        // Reducción de Cooldown (LocalPlayerAttributes + 0x160 / 0x164)
        {
            static bool wasCdActive = false;
            static float origActiveCd = 0.0f, origSkillCd = 0.0f;
            if (CooldownReduction) {
                uint32_t attr = 0;
                if (ReadZ(localPlayer + LocalPlayerAttributes, attr) && attr > 0x10000) {
                    if (!wasCdActive) {
                        ReadZ(attr + 0x160, origActiveCd);
                        ReadZ(attr + 0x164, origSkillCd);
                        wasCdActive = true;
                    }
                    WriteZ<float>(attr + 0x160, 0.5f);
                    WriteZ<float>(attr + 0x164, 0.5f);
                }
            } else if (wasCdActive) {
                uint32_t attr = 0;
                if (ReadZ(localPlayer + LocalPlayerAttributes, attr) && attr > 0x10000) {
                    WriteZ<float>(attr + 0x160, origActiveCd);
                    WriteZ<float>(attr + 0x164, origSkillCd);
                }
                wasCdActive = false;
            }
        }

        // Speed Run (LocalPlayerAttributes + FallingSpeedUpScale = 0x20C / RunSpeedUpScale = 0x210)
        {
            static bool wasSpeedActive = false;
            static float origFallSpeed = 1.0f, origRunSpeed = 1.0f;
            if (SpeedRunEnabled) {
                uint32_t attr = 0;
                if (ReadZ(localPlayer + LocalPlayerAttributes, attr) && attr > 0x10000) {
                    if (!wasSpeedActive) {
                        ReadZ(attr + 0x20C, origFallSpeed);
                        ReadZ(attr + 0x210, origRunSpeed);
                        wasSpeedActive = true;
                    }
                    WriteZ<float>(attr + 0x20C, SpeedRunValue);
                    WriteZ<float>(attr + 0x210, SpeedRunValue);
                }
            } else if (wasSpeedActive) {
                uint32_t attr = 0;
                if (ReadZ(localPlayer + LocalPlayerAttributes, attr) && attr > 0x10000) {
                    WriteZ<float>(attr + 0x20C, origFallSpeed);
                    WriteZ<float>(attr + 0x210, origRunSpeed);
                }
                wasSpeedActive = false;
            }
        }

        // TP Wall (ProyectoPremiun/EspLines/Exploits/TpWall.cpp: 1 clic/tecla = 1 paso con pin de 6ms para atravesar paredes)
        {
            static bool tpKeyPrev = false;
            bool keyDown = (TpWallBind > 0) && ((GetAsyncKeyState(TpWallBind) & 0x8000) != 0);
            bool keyTriggered = keyDown && !tpKeyPrev;
            tpKeyPrev = keyDown;

            if (keyTriggered || TpWallEnabled) {
                TpWallEnabled = true;

                uint32_t rootBonePtr = 0, t1 = 0, t2 = 0, matrixPtr = 0;
                if (ReadZ(localPlayer + Root, rootBonePtr) && rootBonePtr > 0x10000 &&
                    ReadZ(rootBonePtr + 0x8, t1) && t1 > 0x10000 &&
                    ReadZ(t1 + 0x8, t2) && t2 > 0x10000 &&
                    ReadZ(t2 + 0x20, matrixPtr) && matrixPtr > 0x10000) {
                    Vector3 currentPos{};
                    if (ReadZ(matrixPtr + 0x60, currentPos)) {
                        Vector3 forward = Normalize(Vector3{ viewMatrix.m02, viewMatrix.m12, viewMatrix.m22 });
                        Vector3 newPos{
                            currentPos.x + forward.x * TpWallDistance,
                            currentPos.y + forward.y * TpWallDistance,
                            currentPos.z + forward.z * TpWallDistance
                        };

                        LARGE_INTEGER freq{}, start{}, now{};
                        QueryPerformanceFrequency(&freq);
                        QueryPerformanceCounter(&start);
                        do {
                            WriteZ<Vector3>(matrixPtr + 0x60, newPos);
                            QueryPerformanceCounter(&now);
                        } while ((double)(now.QuadPart - start.QuadPart) < 6.0 * (double)freq.QuadPart / 1000.0);
                    }
                }

                TpWallEnabled = false;
            }
        }

        TeleSpotCombo::Tick(staticGameFacade, currentGame, currentMatch, localPlayer, entities, entitiesCount, viewMatrix.m02, viewMatrix.m22);

        if (TeleSpotCombo::ShouldDrawHudOverlay()) {
            ImDrawList* tsDl = ImGui::GetBackgroundDrawList();
            const char* tsLine1 = TeleSpotCombo::GetStatus();
            const char* tsLine2 = TeleSpotCombo::GetDiagReport();
            const char* showTxt = (tsLine1 && tsLine1[0]) ? tsLine1 : tsLine2;
            if (showTxt && showTxt[0]) {
                ImVec2 pos((float)x + 20.0f, (float)y + 56.0f);
                tsDl->AddText(ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 230), showTxt);
                tsDl->AddText(pos, IM_COL32(80, 225, 255, 255), showTxt);
                if (tsLine1 && tsLine1[0] && tsLine2 && tsLine2[0]) {
                    ImVec2 pos2(pos.x, pos.y + 16.0f);
                    tsDl->AddText(ImVec2(pos2.x + 1.0f, pos2.y + 1.0f), IM_COL32(0, 0, 0, 230), tsLine2);
                    tsDl->AddText(pos2, IM_COL32(255, 220, 100, 255), tsLine2);
                }
            }
        }

        // Ghost Lag: esqueleto congelado + circulo adornado en la posicion de origen
        {
            static bool s_ghostVisualOn = false;
            static bool s_ghostAnchorValid = false;
            static Vector3 s_ghostAnchor{};
            static BonePositions s_ghostBones{};
            static bool s_ghostBonesValid = false;

            if (!GhostLagEnabled) {
                s_ghostVisualOn = false;
                s_ghostAnchorValid = false;
                s_ghostBonesValid = false;
            } else {
                if (!s_ghostVisualOn) {
                    s_ghostVisualOn = true;
                    s_ghostBones = BonePositions{};
                    s_ghostBonesValid = false;
                    s_ghostAnchorValid = false;

                    std::array<std::pair<uint32_t, Vector3*>, 16> localBones = { {
                        { (uint32_t)Head,         &s_ghostBones.Cabeza },
                        { (uint32_t)Spine,        &s_ghostBones.Columna },
                        { (uint32_t)Root,         &s_ghostBones.Raiz },
                        { (uint32_t)Hip,          &s_ghostBones.Cadera },
                        { (uint32_t)LeftSholder,  &s_ghostBones.HombroIzquierdo },
                        { (uint32_t)LeftElbow,    &s_ghostBones.CodoIzquierdo },
                        { (uint32_t)LeftWrist,    &s_ghostBones.MunecaIzquierda },
                        { (uint32_t)LeftHand,     &s_ghostBones.ManoIzquierda },
                        { (uint32_t)RightSholder, &s_ghostBones.HombroDerecho },
                        { (uint32_t)RightElbow,   &s_ghostBones.CodoDerecho },
                        { (uint32_t)RightWrist,   &s_ghostBones.MunecaDerecha },
                        { (uint32_t)RightHand,    &s_ghostBones.ManoDerecha },
                        { (uint32_t)LeftCalf,     &s_ghostBones.PantorrillaIzquierda },
                        { (uint32_t)LeftFoot,     &s_ghostBones.PieIzquierdo },
                        { (uint32_t)RightCalf,    &s_ghostBones.PantorrillaDerecha },
                        { (uint32_t)RightFoot,    &s_ghostBones.PieDerecho }
                    } };
                    for (const auto& [bOff, bDst] : localBones) {
                        uint32_t bonePtr = 0;
                        if (ReadZ(localPlayer + bOff, bonePtr) && bonePtr > 0x10000) {
                            Vector3 p{};
                            if (GetNodePosition(bonePtr, p) && (p.x != 0.f || p.y != 0.f || p.z != 0.f)) {
                                *bDst = p;
                            }
                        }
                    }

                    auto nonZero = [](const Vector3& v) { return v.x != 0.f || v.y != 0.f || v.z != 0.f; };
                    if (nonZero(s_ghostBones.Raiz)) {
                        s_ghostAnchor = s_ghostBones.Raiz;
                        s_ghostAnchorValid = true;
                    } else {
                        s_ghostAnchor = Vector3{ mainPos.x, mainPos.y - 1.5f, mainPos.z };
                        s_ghostAnchorValid = true;
                    }
                    s_ghostBonesValid = nonZero(s_ghostBones.Cabeza) && nonZero(s_ghostBones.Cadera);
                }

                if (s_ghostAnchorValid) {
                    ImDrawList* dl = ImGui::GetBackgroundDrawList();
                    dl->PushClipRect(ImVec2(x, y), ImVec2(x + (float)width, y + (float)height), true);

                    const double tNow = ImGui::GetTime();
                    const float pulse = 0.5f + 0.5f * sinf((float)tNow * 3.5f);
                    const ImU32 glowOuter = IM_COL32(0, 220, 255, (int)(55 + 45 * pulse));
                    const ImU32 mainCol   = IM_COL32(0, 235, 255, 230);
                    const ImU32 innerCol  = IM_COL32(170, 95, 255, 220);
                    const ImU32 tickCol   = IM_COL32(255, 255, 255, 235);

                    auto project = [&](const Vector3& wPos, ImVec2& out) -> bool {
                        if (wPos.x == 0.f && wPos.y == 0.f && wPos.z == 0.f) return false;
                        ImVec2 sp = WorldToScreenImVec2(viewMatrix, wPos, width, height);
                        if (sp.x < 1.0f || sp.y < 1.0f || sp.x >= (float)width || sp.y >= (float)height) return false;
                        out = ImVec2(x + sp.x, y + sp.y);
                        return true;
                    };

                    // Anillo exterior + resplandor
                    constexpr int kSegs = 64;
                    constexpr float kTwoPi = 6.2831853f;
                    constexpr float kOuterR = 1.20f;
                    constexpr float kInnerR = 0.82f;
                    ImVec2 prevOut{}, prevIn{};
                    bool hasPrevOut = false, hasPrevIn = false;
                    const float rot = (float)tNow * 1.15f;

                    for (int i = 0; i <= kSegs; ++i) {
                        float a = (float)i * (kTwoPi / (float)kSegs);
                        ImVec2 spOut{};
                        bool okOut = project(Vector3{ s_ghostAnchor.x + cosf(a) * kOuterR, s_ghostAnchor.y, s_ghostAnchor.z + sinf(a) * kOuterR }, spOut);
                        if (okOut && hasPrevOut) {
                            dl->AddLine(prevOut, spOut, glowOuter, 6.0f);
                            dl->AddLine(prevOut, spOut, mainCol, 2.0f);
                        }
                        prevOut = spOut;
                        hasPrevOut = okOut;

                        // Anillo interior giratorio segmentado (espacios decorativos)
                        float aIn = a - rot;
                        ImVec2 spIn{};
                        bool okIn = project(Vector3{ s_ghostAnchor.x + cosf(aIn) * kInnerR, s_ghostAnchor.y + 0.02f, s_ghostAnchor.z + sinf(aIn) * kInnerR }, spIn);
                        if (okIn && hasPrevIn && ((i % 4) != 0)) {
                            dl->AddLine(prevIn, spIn, innerCol, 1.8f);
                        }
                        prevIn = spIn;
                        hasPrevIn = okIn;
                    }

                    // 8 marcas radiales y 4 rombos orbitales giratorios
                    for (int k = 0; k < 8; ++k) {
                        float a = rot + (float)k * (kTwoPi / 8.0f);
                        ImVec2 pA{}, pB{};
                        bool okA = project(Vector3{ s_ghostAnchor.x + cosf(a) * (kInnerR + 0.08f), s_ghostAnchor.y, s_ghostAnchor.z + sinf(a) * (kInnerR + 0.08f) }, pA);
                        bool okB = project(Vector3{ s_ghostAnchor.x + cosf(a) * (kOuterR + 0.14f), s_ghostAnchor.y, s_ghostAnchor.z + sinf(a) * (kOuterR + 0.14f) }, pB);
                        if (okA && okB) {
                            dl->AddLine(pA, pB, (k % 2 == 0) ? tickCol : mainCol, (k % 2 == 0) ? 2.0f : 1.2f);
                        }
                        if (k % 2 == 0) {
                            ImVec2 pOrb{};
                            if (project(Vector3{ s_ghostAnchor.x + cosf(a) * kOuterR, s_ghostAnchor.y, s_ghostAnchor.z + sinf(a) * kOuterR }, pOrb)) {
                                dl->AddQuadFilled(
                                    ImVec2(pOrb.x, pOrb.y - 4.0f),
                                    ImVec2(pOrb.x + 4.0f, pOrb.y),
                                    ImVec2(pOrb.x, pOrb.y + 4.0f),
                                    ImVec2(pOrb.x - 4.0f, pOrb.y),
                                    tickCol);
                            }
                        }
                    }

                    // Esqueleto congelado en la posicion de origen
                    if (s_ghostBonesValid) {
                        const ImU32 boneGlow = IM_COL32(0, 210, 255, 70);
                        const ImU32 boneLine = IM_COL32(110, 245, 255, 235);
                        const ImU32 jointCol = IM_COL32(255, 255, 255, 220);

                        const std::pair<Vector3, Vector3> segs[] = {
                            { s_ghostBones.Cabeza, s_ghostBones.Columna },
                            { s_ghostBones.Columna, s_ghostBones.Cadera },
                            { s_ghostBones.Cadera, s_ghostBones.PantorrillaDerecha },
                            { s_ghostBones.PantorrillaDerecha, s_ghostBones.PieDerecho },
                            { s_ghostBones.Cadera, s_ghostBones.PantorrillaIzquierda },
                            { s_ghostBones.PantorrillaIzquierda, s_ghostBones.PieIzquierdo },
                            { s_ghostBones.Columna, s_ghostBones.HombroDerecho },
                            { s_ghostBones.HombroDerecho, s_ghostBones.CodoDerecho },
                            { s_ghostBones.CodoDerecho, s_ghostBones.ManoDerecha },
                            { s_ghostBones.Columna, s_ghostBones.HombroIzquierdo },
                            { s_ghostBones.HombroIzquierdo, s_ghostBones.CodoIzquierdo },
                            { s_ghostBones.CodoIzquierdo, s_ghostBones.ManoIzquierda }
                        };

                        for (const auto& sg : segs) {
                            ImVec2 p1{}, p2{};
                            if (project(sg.first, p1) && project(sg.second, p2)) {
                                float dx = p1.x - p2.x, dy = p1.y - p2.y;
                                if ((dx * dx + dy * dy) < (600.0f * 600.0f)) {
                                    dl->AddLine(p1, p2, boneGlow, 4.5f);
                                    dl->AddLine(p1, p2, boneLine, 1.6f);
                                    dl->AddCircleFilled(p1, 2.2f, jointCol);
                                }
                            }
                        }

                        ImVec2 spHead{}, spSpine{};
                        if (project(s_ghostBones.Cabeza, spHead)) {
                            float headR = 7.0f;
                            if (project(s_ghostBones.Columna, spSpine)) {
                                float d = fabsf(spHead.y - spSpine.y) * 0.42f;
                                headR = std::clamp(d, 4.0f, 18.0f);
                            }
                            dl->AddCircle(spHead, headR, boneGlow, 24, 3.5f);
                            dl->AddCircle(spHead, headR, boneLine, 24, 1.5f);

                            float distGhost = Vector3::Distance(mainPos, s_ghostBones.Cabeza);
                            char tag[48];
                            snprintf(tag, sizeof(tag), "GHOST %.1fm", distGhost);
                            ImVec2 tSz = ImGui::CalcTextSize(tag);
                            dl->AddText(ImVec2(spHead.x - tSz.x * 0.5f, spHead.y - headR - 16.0f), tickCol, tag);
                        }
                    } else {
                        ImVec2 spCenter{};
                        if (project(s_ghostAnchor, spCenter)) {
                            dl->AddText(ImVec2(spCenter.x - 18.0f, spCenter.y - 18.0f), tickCol, "GHOST");
                        }
                    }

                    dl->PopClipRect();
                }
            }
        }

        // Tela Parada (TelaParada.cpp)
        if (TelaParadaEnabled) {
            constexpr uint32_t offUserControl = 0x344;
            constexpr uint32_t offAxisData = 0x34;
            constexpr uint32_t offFingerInDashArea = 0x4C;
            constexpr uint32_t offIsTouched = 0x37;
            constexpr uint32_t offLockFingerInDashArea = 0x50;
            constexpr uint32_t offDashByMovingJoystick = 0x58;

            uint32_t userControl = 0, axisDataArray = 0, moveAxisData = 0;
            if (ReadZ(localPlayer + offUserControl, userControl) && userControl >= 0x10000 && userControl != 0xFFFFFFFF &&
                ReadZ(userControl + offAxisData, axisDataArray) && axisDataArray >= 0x10000 && axisDataArray != 0xFFFFFFFF &&
                ReadZ(axisDataArray + 0x10, moveAxisData) && moveAxisData >= 0x10000 && moveAxisData != 0xFFFFFFFF) {
                bool isTouched = false;
                if (ReadZ(moveAxisData + offIsTouched, isTouched) && isTouched) {
                    WriteZ<bool>(userControl + offLockFingerInDashArea, false);
                    WriteZ<bool>(userControl + offDashByMovingJoystick, true);
                    WriteZ<int>(userControl + offFingerInDashArea, 1);
                } else {
                    WriteZ<int>(userControl + offFingerInDashArea, 0);
                }
            }
        }
        

        if (NoRecoil) {
            uint32_t weapon = 0;
            if (ReadZ(localPlayer + Weapon, weapon) && weapon != 0) {
                uint32_t weaponData = 0;
                if (ReadZ(weapon + WeaponData, weaponData) && weaponData != 0) {
                    WriteZ<float>(weaponData + WeaponRecoil, 0.0f);
                }
            }
        }


        // --- FAST FIRE (Usando Scale) ---
        if (FastFire) {
            uint32_t attributes = 0;
            if (ReadZ(localPlayer + LocalPlayerAttributes, attributes) && attributes != 0) {

                // Usamos un multiplicador MENOR a 1.0f.
                // 0.5f = 50% del tiempo normal (el doble de rápido, muy seguro).
                // 0.1f = 10% del tiempo normal (súper rápido, tipo hack).
                // Prueba con 0.2f o 0.1f para ver el límite antes de que el juego te patee.
                WriteZ<float>(attributes + PA_FireIntervalScaleBuffECA, 0.5f);

            }
        }

        static bool isFlywallActive2 = false;
        static Vector3 flywallPosition2 = Vector3(0, 0, 0);
        static float flywallOffset2 = 1.9f;
        static int flywallTickDelay2 = 1;   
        if (FlyWall) {
            uint32_t rootPtr = 0;
            if (localPlayer == 0) {}
            else if (!ReadZ<uint32_t>(localPlayer + (uint32_t)Root, rootPtr) || rootPtr == 0) {}
            else {
                uint32_t t1 = 0;
                if (!ReadZ<uint32_t>(rootPtr + 0x8, t1) || t1 == 0) {}
                else {
                    uint32_t t2 = 0;
                    if (!ReadZ<uint32_t>(t1 + 0x8, t2) || t2 == 0) {}
                    else {
                        uint32_t matrixPtr = 0;
                        if (!ReadZ<uint32_t>(t2 + 0x20, matrixPtr) || matrixPtr == 0) {}
                        else {
                            Vector3 currentPos;
                            if (!ReadZ<Vector3>(matrixPtr + 0x60, currentPos)) {}
                            else {
                                if (!isFlywallActive2) {
                                    Vector3 newPos = currentPos;
                                    newPos.y -= flywallOffset2;

                                    for (int i = 0; i < 50; i++)
                                    {
                                        WriteZ<Vector3>(matrixPtr + 0x60, newPos);
                                        std::this_thread::sleep_for(std::chrono::milliseconds(flywallTickDelay2));
                                    }
                                    flywallPosition2 = newPos;
                                    isFlywallActive2 = true;
                                }
                                else {
                                    Vector3 posNow;
                                    if (ReadZ<Vector3>(matrixPtr + 0x60, posNow))
                                    {
                                        float delta = Vector3::Distance(posNow, flywallPosition2);
                                        if (delta > 0.3f)
                                        {
                                            isFlywallActive2 = false;
                                            std::this_thread::sleep_for(std::chrono::milliseconds(flywallTickDelay2));
                                        }
                                        else
                                        {
                                            WriteZ<Vector3>(matrixPtr + 0x60, flywallPosition2);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else {
            isFlywallActive2 = false;
        }

        if (PullPlayer)
        {
            bool isCurrentlyFiring = false;
            if (ReadZ(localPlayer + isFiringOffset, isCurrentlyFiring) && isCurrentlyFiring)
                lastFireTime = std::chrono::steady_clock::now();
            bool isFiring = (std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - lastFireTime).count() < fireCooldownMs360);
            if (isFiring)
            {
                uint32_t bestEntity = 0;
                float closestCrosshairDist = FLT_MAX;
                ImVec2 screenCenter(width / 2.0f, height / 2.0f);
                uint32_t targetBoneOffsett;
                if (SelectedPullBone == 0) targetBoneOffsett = Head;
                else if (SelectedPullBone == 1) targetBoneOffsett = Spine;
                else targetBoneOffsett = Root;
                for (uint32_t i = 0; i < entitiesCount; ++i)
                {

                    uint32_t entityAddr = entities + (i * 0x10);

                    int hash = 0;
                    ReadZ(entityAddr + 0x0, hash);
                if (hash < 0) return;

                    
                    ReadZ(entityAddr + 0x0C, entityAddr);
                    if (entityAddr == 0) continue;
                    if (entityAddr == localPlayer) continue;

                 
                    bool isDead = false, isTeam = false;
                    if (!ReadZ(entityAddr + Player_IsDead, isDead) || isDead) continue;
                    uint32_t avatarManager, avatar, avatarData;
                    if (!ReadZ(entityAddr + AvatarManager, avatarManager) ||
                        !ReadZ(avatarManager + Avatar, avatar) ||
                        !ReadZ(avatar + Avatar_Data, avatarData)) continue;
                    if (!ReadZ(avatarData + Avatar_Data_IsTeam, isTeam) || isTeam) continue;
                    bool isKnocked = false;
                    uint32_t shadowBase = 0;
                    if (ReadZ(entityAddr + Player_ShadowBase, shadowBase) && shadowBase != 0) {
                        int pose;
                        if (ReadZ(shadowBase + XPose, pose) && pose == 8) isKnocked = true;
                    }
                if (isKnocked) return;
                    uint32_t boneAddr = 0;
                    if (!ReadZ(entityAddr + targetBoneOffsett, boneAddr)) continue;
                    Vector3 targetPos = {};
                    if (!GetNodePosition(boneAddr, targetPos)) continue;
                    float dist3D = Vector3::Distance(mainPos, targetPos);
                    if (dist3D > PullDis || dist3D < minDistanceToSkip) continue;
                    ImVec2 bone2D = WorldToScreenImVec2(viewMatrix, targetPos, width, height);
                    float crosshairDist = sqrtf(powf(bone2D.x - screenCenter.x, 2) + powf(bone2D.y - screenCenter.y, 2));
                    if (crosshairDist < screenPullRange && crosshairDist < closestCrosshairDist)
                    {
                        closestCrosshairDist = crosshairDist;
                        bestEntity = entityAddr;
                    }
                }

                if (bestEntity)
                {
                    currentPullTarget = bestEntity;
                    uint32_t boneToPull = 0, rootBone = 0;
                    if (ReadZ(bestEntity + targetBoneOffsett, boneToPull) && ReadZ(bestEntity + Root, rootBone))
                    {
                        Vector3 targetBonePos = {}, rootPos = {};
                        if (GetNodePosition(boneToPull, targetBonePos) && GetNodePosition(rootBone, rootPos))
                        {
                            uint32_t trans = 0, obj = 0, matrix = 0;
                            if (ReadZ(rootBone + 0x8, trans) && ReadZ(trans + 0x8, obj) && ReadZ(obj + 0x20, matrix))
                            {
                                if (originalPositions.find(bestEntity) == originalPositions.end())
                                    originalPositions[bestEntity] = rootPos;
                                Vector3 viewDir(viewMatrix.m02, viewMatrix.m12, viewMatrix.m22);
                                viewDir.Normalize();
                                float depth = Vector3::Distance(mainPos, targetBonePos);
                                Vector3 projectedPos = mainPos + (viewDir * depth);
                                Vector3 offset = projectedPos - targetBonePos;
                                pullTime += 0.025f;
                                float pullProgress = fminf(pullTime * suavidad360, 1.0f);
                                Vector3 pulledPos = rootPos + (offset * pullProgress);
                                WriteZ<Vector3>(matrix + 0x60, pulledPos);
                            }
                        }
                    }
                }
            }
            else if (!originalPositions.empty())
            {
                for (auto const& [entityID, pos] : originalPositions)
                {
                    uint32_t rootBone = 0;
                    if (ReadZ(entityID + Root, rootBone))
                    {
                        uint32_t trans = 0, obj = 0, matrix = 0;
                        if (ReadZ(rootBone + 0x8, trans) && ReadZ(trans + 0x8, obj) && ReadZ(obj + 0x20, matrix))
                            WriteZ<Vector3>(matrix + 0x60, pos);
                    }
                }
                originalPositions.clear();
                pullTime = 0.0f;
                currentPullTarget = 0;
            }
        }
    }

