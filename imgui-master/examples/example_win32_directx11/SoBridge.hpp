#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <cmath>
#include <cstdio>
#include "imgui.h"

#pragma comment(lib, "ws2_32.lib")

namespace SoBridge {

#pragma pack(push, 8)
struct SoVector3 {
    float X, Y, Z;
};

struct SoRequest {
    int Mode;
    bool boolean;
    int value;
    int ScreenWidth;
    int ScreenHeight;
    uint64_t playerPtr;
};

static constexpr int kMaxPlayerCount = 60;
struct SoPlayerData {
    SoVector3 headPosition;
    SoVector3 bottomPlayerPosition;
    float health;
    char name[128];
    bool isDieing;
    float distance;
};

struct SoResponse {
    bool Success;
    int PlayerCount;
    SoPlayerData Players[kMaxPlayerCount];
};
#pragma pack(pop)

// State exposed to ImGui
inline std::atomic<bool> g_connected{false};
inline std::atomic<bool> g_injecting{false};
inline std::string g_statusText = "Desconectado";
inline int g_targetPkgIdx = 0; // 0 = com.dts.freefireth, 1 = com.dts.freefiremax

// ESP options
inline bool g_espEnable = false;
inline bool g_espBox = true;
inline bool g_espLine = true;
inline bool g_espHealth = true;
inline bool g_espName = true;
inline bool g_espDistance = true;
inline bool g_espFov = false;

// AimKill & Combat options
inline bool g_aimkill = false;
inline bool g_safeAimkill = false;
inline bool g_downShot = false;
inline bool g_realAimkill = false;
inline bool g_realAimkillV2 = false;
inline bool g_aimkillTp = false;
inline bool g_aimkillRotate = false;
inline int  g_aimkillSpeed = 3;
inline bool g_coverPull = false;
inline bool g_silentKill = false;
inline int  g_fov = 180;
inline bool g_mode360 = false;
inline bool g_downKill = false;
inline bool g_teleport = false;
inline bool g_telekill20m = false;
inline bool g_flyHack = false;
inline bool g_resetGuest = false;

// Extra options
inline bool g_noReload = false;
inline bool g_autoSwitch = false;
inline bool g_medikitRun = false;
inline bool g_highFps = false;
inline bool g_speedHack = false;
inline bool g_snapFly = false;
inline bool g_ghostHack = false;
inline bool g_autoJump = false;
inline bool g_wallHack = false;

inline std::mutex g_sockMtx;
inline SOCKET g_sock = INVALID_SOCKET;
inline std::mutex g_espMtx;
inline SoResponse g_lastEsp{};
inline std::atomic<bool> g_espWorkerRunning{false};
inline std::atomic<float> g_vpW{0.0f};
inline std::atomic<float> g_vpH{0.0f};

inline std::string GetThisDllDir() {
    HMODULE hm = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCSTR)&GetThisDllDir, &hm);
    char path[MAX_PATH] = {0};
    if (hm && GetModuleFileNameA(hm, path, MAX_PATH) > 0) {
        std::string s(path);
        size_t pos = s.find_last_of("\\/");
        if (pos != std::string::npos) return s.substr(0, pos);
    }
    return ".";
}

inline bool FileExistsA(const std::string& p) {
    DWORD a = GetFileAttributesA(p.c_str());
    return (a != INVALID_FILE_ATTRIBUTES) && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

inline std::string FindPayloadFile(const std::string& name, const std::string& fallbackPath) {
    std::string dllDir = GetThisDllDir();
    std::string c1 = dllDir + "\\SoPayload\\" + name;
    if (FileExistsA(c1)) return c1;
    std::string c2 = dllDir + "\\" + name;
    if (FileExistsA(c2)) return c2;
    std::string c3 = ".\\SoPayload\\" + name;
    if (FileExistsA(c3)) return c3;
    if (FileExistsA(fallbackPath)) return fallbackPath;
    return "";
}

inline std::string FindAdbExe() {
    if (FileExistsA(".\\HD-Adb.exe")) return ".\\HD-Adb.exe";
    if (FileExistsA("C:\\Program Files\\BlueStacks_nxt\\HD-Adb.exe"))
        return "C:\\Program Files\\BlueStacks_nxt\\HD-Adb.exe";
    if (FileExistsA("C:\\Program Files\\BlueStacks\\HD-Adb.exe"))
        return "C:\\Program Files\\BlueStacks\\HD-Adb.exe";
    return "adb.exe";
}

inline std::string RunProcessCapture(const std::string& cmdLine) {
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;
    HANDLE hRead = NULL, hWrite = NULL;
    if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return "";
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdOutput = hWrite;
    si.hStdError = hWrite;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi{};
    std::string mutableCmd = cmdLine;
    BOOL ok = CreateProcessA(nullptr, &mutableCmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(hWrite);
    if (!ok) {
        CloseHandle(hRead);
        return "";
    }

    std::string out;
    char buf[1024];
    DWORD bytesRead = 0;
    while (ReadFile(hRead, buf, sizeof(buf) - 1, &bytesRead, nullptr) && bytesRead > 0) {
        buf[bytesRead] = '\0';
        out += buf;
    }
    WaitForSingleObject(pi.hProcess, 15000);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(hRead);
    return out;
}

inline void CloseTcp() {
    std::lock_guard<std::mutex> lk(g_sockMtx);
    if (g_sock != INVALID_SOCKET) {
        closesocket(g_sock);
        g_sock = INVALID_SOCKET;
    }
    g_connected = false;
}

inline bool EnsureTcpConnected() {
    std::lock_guard<std::mutex> lk(g_sockMtx);
    if (g_sock != INVALID_SOCKET) return true;

    static bool wsaInit = false;
    if (!wsaInit) {
        WSADATA wsa{};
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return false;
        wsaInit = true;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) return false;

    DWORD timeoutMs = 1500;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(47777);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(s, (sockaddr*)&addr, sizeof(addr)) != 0) {
        closesocket(s);
        g_connected = false;
        return false;
    }

    g_sock = s;
    g_connected = true;
    return true;
}

inline bool SendAndRecv(const SoRequest& req, SoResponse& resp) {
    std::lock_guard<std::mutex> lk(g_sockMtx);
    if (g_sock == INVALID_SOCKET) return false;

    const char* sendBuf = reinterpret_cast<const char*>(&req);
    int totalSent = 0;
    while (totalSent < (int)sizeof(req)) {
        int n = send(g_sock, sendBuf + totalSent, (int)sizeof(req) - totalSent, 0);
        if (n <= 0) {
            closesocket(g_sock);
            g_sock = INVALID_SOCKET;
            g_connected = false;
            return false;
        }
        totalSent += n;
    }

    char* recvBuf = reinterpret_cast<char*>(&resp);
    int totalRecv = 0;
    while (totalRecv < (int)sizeof(resp)) {
        int n = recv(g_sock, recvBuf + totalRecv, (int)sizeof(resp) - totalRecv, 0);
        if (n <= 0) {
            closesocket(g_sock);
            g_sock = INVALID_SOCKET;
            g_connected = false;
            return false;
        }
        totalRecv += n;
    }
    return true;
}

inline bool SendFeature(int mode, bool enabled) {
    if (!EnsureTcpConnected()) return false;
    SoRequest req{};
    req.Mode = mode;
    req.boolean = enabled;
    SoResponse resp{};
    return SendAndRecv(req, resp);
}

inline bool SendValue(int mode, int value) {
    if (!EnsureTcpConnected()) return false;
    SoRequest req{};
    req.Mode = mode;
    req.value = value;
    SoResponse resp{};
    return SendAndRecv(req, resp);
}

inline void StartEspWorkerIfNeeded() {
    bool expected = false;
    if (!g_espWorkerRunning.compare_exchange_strong(expected, true)) return;
    std::thread([]() {
        while (true) {
            if (g_connected && g_espEnable) {
                float vw = g_vpW.load();
                float vh = g_vpH.load();
                int sw = (int)(vw > 1.0f ? vw : 1920.0f);
                int sh = (int)(vh > 1.0f ? vh : 1080.0f);
                SoRequest req{};
                req.Mode = 99; // Mode::EspMode
                req.ScreenWidth = sw;
                req.ScreenHeight = sh;
                SoResponse resp{};
                if (SendAndRecv(req, resp) && resp.Success) {
                    std::lock_guard<std::mutex> lk(g_espMtx);
                    g_lastEsp = resp;
                }
                Sleep(16);
            } else {
                Sleep(100);
            }
        }
    }).detach();
}

inline std::string FindOrConnectAdbDevice(const std::string& adb) {
    auto parseFirstOnline = [](const std::string& out) -> std::string {
        size_t pos = 0;
        while (pos < out.size()) {
            size_t eol = out.find('\n', pos);
            if (eol == std::string::npos) eol = out.size();
            std::string line = out.substr(pos, eol - pos);
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
            pos = eol + 1;
            if (line.empty() || line.find("List of devices") != std::string::npos) continue;
            size_t tab = line.find('\t');
            if (tab != std::string::npos && line.substr(tab + 1) == "device") {
                return line.substr(0, tab);
            }
        }
        return "";
    };

    std::string dev = parseFirstOnline(RunProcessCapture("\"" + adb + "\" devices"));
    if (!dev.empty()) return dev;

    static const int ports[] = { 5555, 5556, 5557, 5558, 5559, 5510, 5565 };
    for (int port : ports) {
        RunProcessCapture("\"" + adb + "\" connect 127.0.0.1:" + std::to_string(port));
        dev = parseFirstOnline(RunProcessCapture("\"" + adb + "\" devices"));
        if (!dev.empty()) return dev;
    }
    return "";
}

inline void InjectCoreSoAsync() {
    if (g_injecting.exchange(true)) return;
    g_statusText = "Conectando ADB...";
    std::thread([]() {
        std::string adb = FindAdbExe();
        std::string soPath = FindPayloadFile("libamithcore.so",
            "C:\\Users\\asm\\Documents\\apk\\app\\build\\intermediates\\stripped_native_libs\\debug\\out\\lib\\armeabi-v7a\\libamithcore.so");
        std::string x86Inj = FindPayloadFile("libinjectEmulator.so",
            "C:\\Users\\asm\\Documents\\apk\\app\\src\\main\\jniLibs\\armeabi-v7a\\libinjectEmulator.so");
        std::string armInj = FindPayloadFile("injectarm",
            "C:\\Users\\asm\\Documents\\apk\\app\\src\\main\\assets\\injectarm");

        if (soPath.empty()) {
            g_statusText = "ERROR: Falta libamithcore.so";
            g_injecting = false;
            return;
        }

        std::string dev = FindOrConnectAdbDevice(adb);
        if (dev.empty()) {
            g_statusText = "ERROR: Sin dispositivo ADB (activa ADB en BlueStacks)";
            g_injecting = false;
            return;
        }
        std::string adbDev = "\"" + adb + "\" -s " + dev + " ";
        std::string pkg = (g_targetPkgIdx == 1) ? "com.dts.freefiremax" : "com.dts.freefireth";

        g_statusText = "Subiendo .so...";
        std::string arch = RunProcessCapture(adbDev + "shell uname -m");
        bool isX86 = (arch.find("86") != std::string::npos || arch.find("amd64") != std::string::npos);
        std::string injPath = isX86 ? (!x86Inj.empty() ? x86Inj : armInj) : (!armInj.empty() ? armInj : x86Inj);
        if (injPath.empty()) {
            g_statusText = "ERROR: Falta inyector";
            g_injecting = false;
            return;
        }

        RunProcessCapture(adbDev + "push \"" + soPath + "\" /data/local/tmp/libamithcore.so");
        RunProcessCapture(adbDev + "push \"" + injPath + "\" /data/local/tmp/libinject");
        RunProcessCapture(adbDev + "shell \"chmod 755 /data/local/tmp/libinject /data/local/tmp/libamithcore.so && chcon u:object_r:apk_data_file:s0 /data/local/tmp/libamithcore.so 2>/dev/null || true\"");

        // Find working su
        std::string suPath;
        static const char* suCands[] = {
            "/boot/android/android/system/xbin/bstk/su",
            "/system/xbin/su",
            "/system/bin/su",
            "su"
        };
        for (const char* cand : suCands) {
            std::string idOut = RunProcessCapture(adbDev + "shell \"" + std::string(cand) + " -c id\"");
            if (idOut.find("uid=0") != std::string::npos) {
                suPath = cand;
                break;
            }
        }
        if (suPath.empty()) {
            g_statusText = "ERROR: Sin Root (su) en BlueStacks";
            g_injecting = false;
            return;
        }

        g_statusText = "Inyectando en " + pkg + "...";
        std::string preCheck = RunProcessCapture(adbDev + "shell \"" + suPath + " -c 'P=$(pidof " + pkg + "); if [ -z \\\"$P\\\" ]; then echo ERR_NO_PID; elif grep -q linker64 /proc/$P/maps 2>/dev/null; then echo ERR_64BIT; else echo OK_32BIT; fi'\"");
        if (preCheck.find("ERR_NO_PID") != std::string::npos) {
            g_statusText = "ERROR: Abre Free Fire primero";
            g_injecting = false;
            return;
        }
        if (preCheck.find("ERR_64BIT") != std::string::npos) {
            g_statusText = "ERROR: Free Fire es 64-bit (usa 32-bit)";
            g_injecting = false;
            return;
        }

        std::string injArgs = "/data/local/tmp/libinject -pkg " + pkg + " -lib /data/local/tmp/libamithcore.so";
        if (isX86) injArgs += " -open";

        std::string injOut = RunProcessCapture(adbDev + "shell \"" + suPath + " -c '" + injArgs + "'\"");
        RunProcessCapture(adbDev + "shell \"rm -f /data/local/tmp/libinject /data/local/tmp/libamithcore.so /data/local/tmp/libmeuovo.so\"");
        if (injOut.find("Injection failed") != std::string::npos || injOut.find("E: ") != std::string::npos) {
            size_t ePos = injOut.find("E: ");
            std::string errMsg = (ePos != std::string::npos) ? injOut.substr(ePos, 64) : "Injection failed";
            for (char& c : errMsg) if (c == '\r' || c == '\n') c = ' ';
            g_statusText = errMsg;
            g_injecting = false;
            return;
        }
        RunProcessCapture(adbDev + "forward tcp:47777 tcp:47777");
        Sleep(400);

        // Retry TCP connect briefly
        bool ok = false;
        for (int i = 0; i < 12; ++i) {
            if (EnsureTcpConnected()) {
                SoRequest initReq{};
                initReq.Mode = 1; // InitMode
                SoResponse initResp{};
                if (SendAndRecv(initReq, initResp) && initResp.Success) {
                    ok = true;
                    break;
                }
            }
            Sleep(250);
        }

        if (ok) {
            g_statusText = "SO Conectado (TCP 47777)";
            StartEspWorkerIfNeeded();
        } else {
            g_statusText = "Fallo TCP 47777 (" + dev + ")";
        }
        g_injecting = false;
    }).detach();
}

inline void DrawSoEsp(float vpX = 0.0f, float vpY = 0.0f, float vpW = 0.0f, float vpH = 0.0f) {
    if (!g_connected || !g_espEnable) return;
    ImGuiIO& io = ImGui::GetIO();
    float sw = (vpW > 1.0f) ? vpW : io.DisplaySize.x;
    float sh = (vpH > 1.0f) ? vpH : io.DisplaySize.y;
    if (vpW <= 1.0f || vpH <= 1.0f) {
        vpX = 0.0f;
        vpY = 0.0f;
    }
    if (sw <= 1.0f || sh <= 1.0f) return;
    g_vpW.store(sw);
    g_vpH.store(sh);

    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    if (!dl) return;

    if (g_espFov && !g_mode360) {
        dl->AddCircle(ImVec2(vpX + sw * 0.5f, vpY + sh * 0.5f), (float)g_fov, IM_COL32(255, 255, 255, 180), 48, 1.5f);
    }

    SoResponse snap{};
    {
        std::lock_guard<std::mutex> lk(g_espMtx);
        snap = g_lastEsp;
    }
    if (!snap.Success || snap.PlayerCount <= 0) return;

    int count = snap.PlayerCount;
    if (count > kMaxPlayerCount) count = kMaxPlayerCount;

    for (int i = 0; i < count; ++i) {
        const SoPlayerData& d = snap.Players[i];
        if (!std::isfinite(d.distance) || d.distance <= 0.0f || d.distance > 280.0f) continue;
        if (!std::isfinite(d.health) || d.health <= 0.0f) continue;
        if (d.headPosition.Z < 0.1f || d.bottomPlayerPosition.Z < 0.1f) continue;

        float headY = vpY + (sh - d.headPosition.Y);
        float rootY = vpY + (sh - d.bottomPlayerPosition.Y);
        float rawH = fabsf(rootY - headY);
        if (rawH < 5.0f || rawH > 1000.0f) continue;

        float boxH = rawH * 1.12f;
        float boxW = rawH * 0.58f;
        float boxY = (headY < rootY ? headY : rootY) - (rawH * 0.06f);
        float centerX = vpX + (d.headPosition.X + d.bottomPlayerPosition.X) * 0.5f;
        float boxX = centerX - (boxW * 0.5f);

        if (boxX >= vpX + sw || boxX + boxW <= vpX || boxY >= vpY + sh || boxY + boxH <= vpY) continue;

        ImU32 col = d.isDieing ? IM_COL32(255, 50, 50, 255) : IM_COL32(255, 255, 255, 255);

        if (g_espBox) {
            dl->AddRect(ImVec2(boxX, boxY), ImVec2(boxX + boxW, boxY + boxH), col, 0.0f, 0, 1.5f);
        }
        if (g_espLine) {
            dl->AddLine(ImVec2(vpX + sw * 0.5f, vpY), ImVec2(centerX, boxY), col, 1.2f);
        }
        if (g_espHealth && !d.isDieing) {
            float hpPct = d.health / 200.0f;
            if (hpPct < 0.0f) hpPct = 0.0f;
            if (hpPct > 1.0f) hpPct = 1.0f;
            float barW = 4.0f;
            float barX = boxX - 6.0f;
            dl->AddRectFilled(ImVec2(barX, boxY), ImVec2(barX + barW, boxY + boxH), IM_COL32(0, 0, 0, 160));
            dl->AddRectFilled(ImVec2(barX, boxY + boxH * (1.0f - hpPct)), ImVec2(barX + barW, boxY + boxH),
                              IM_COL32(40, 230, 80, 255));
        }
        if (g_espName && !d.isDieing && d.name[0] != '\0') {
            ImVec2 sz = ImGui::CalcTextSize(d.name);
            dl->AddText(ImVec2(centerX - sz.x * 0.5f, boxY + boxH + 2.0f), IM_COL32(255, 255, 255, 255), d.name);
        }
        if (g_espDistance && !d.isDieing) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%dm", (int)d.distance);
            ImVec2 sz = ImGui::CalcTextSize(buf);
            float yOff = (g_espName && d.name[0] != '\0') ? 16.0f : 2.0f;
            dl->AddText(ImVec2(centerX - sz.x * 0.5f, boxY + boxH + yOff), IM_COL32(255, 220, 100, 255), buf);
        }
    }
}

} // namespace SoBridge

