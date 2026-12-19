#pragma once

#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>

#include <cctype>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "bcrypt.lib")

namespace AuthClient {

inline constexpr const wchar_t* kApiHost = L"oficial-auth-backend.onrender.com";
inline constexpr const wchar_t* kApiPath = L"/api/1.0";
inline constexpr const char* kAppName = "test";
inline constexpr const char* kOwnerId = "d41eac8e56";
inline constexpr const char* kAppSecret = "8f2ac3edc7355bac612f63401c62c0f3a78fcd2845213eda20c7761049d0a177";
inline constexpr const char* kAppVersion = "1.0";

inline std::string BytesToHex(const unsigned char* data, size_t len) {
    static const char kHex[] = "0123456789abcdef";
    std::string out;
    out.resize(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out[i * 2] = kHex[(data[i] >> 4) & 0xF];
        out[i * 2 + 1] = kHex[data[i] & 0xF];
    }
    return out;
}

inline std::string HexEncode(const std::string& text) {
    return BytesToHex(reinterpret_cast<const unsigned char*>(text.data()), text.size());
}

inline bool HexToBytes(const std::string& hex, std::vector<unsigned char>& out) {
    if (hex.size() % 2 != 0) return false;
    out.resize(hex.size() / 2);
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < out.size(); ++i) {
        int hi = hexVal(hex[i * 2]);
        int lo = hexVal(hex[i * 2 + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = static_cast<unsigned char>((hi << 4) | lo);
    }
    return true;
}

inline std::string UrlEncode(const std::string& v) {
    std::ostringstream oss;
    for (unsigned char c : v) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            oss << static_cast<char>(c);
        } else {
            oss << '%' << std::uppercase << std::setw(2) << std::setfill('0') << std::hex << static_cast<int>(c) << std::dec;
        }
    }
    return oss.str();
}

inline std::string RandomHex32() {
    unsigned char buf[16]{};
    if (BCryptGenRandom(nullptr, buf, sizeof(buf), BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
        std::random_device rd;
        for (size_t i = 0; i < sizeof(buf); ++i) {
            buf[i] = static_cast<unsigned char>(rd() & 0xFF);
        }
    }
    return BytesToHex(buf, sizeof(buf));
}

inline bool Sha256Hex(const std::string& input, std::string& outHex) {
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_HASH_HANDLE hHash = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) return false;
    DWORD hashLen = 0, cbData = 0;
    bool ok = false;
    if (BCryptGetProperty(hAlg, BCRYPT_HASH_LENGTH, reinterpret_cast<PUCHAR>(&hashLen), sizeof(hashLen), &cbData, 0) == 0 &&
        hashLen == 32 &&
        BCryptCreateHash(hAlg, &hHash, nullptr, 0, nullptr, 0, 0) == 0) {
        if (BCryptHashData(hHash, reinterpret_cast<PUCHAR>(const_cast<char*>(input.data())), static_cast<ULONG>(input.size()), 0) == 0) {
            unsigned char digest[32]{};
            if (BCryptFinishHash(hHash, digest, sizeof(digest), 0) == 0) {
                outHex = BytesToHex(digest, sizeof(digest));
                ok = true;
            }
        }
        BCryptDestroyHash(hHash);
    }
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return ok;
}

inline bool AesCbcCrypt(bool encrypt, const unsigned char* inBuf, size_t inLen,
                        const std::string& encKey, const std::string& initIv,
                        std::vector<unsigned char>& outBuf) {
    std::string keySha, ivSha;
    if (!Sha256Hex(encKey, keySha) || !Sha256Hex(initIv, ivSha)) return false;
    if (keySha.size() < 32 || ivSha.size() < 16) return false;

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;
    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0) != 0) return false;

    bool ok = false;
    if (BCryptSetProperty(hAlg, BCRYPT_CHAINING_MODE,
                          reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)),
                          sizeof(BCRYPT_CHAIN_MODE_CBC), 0) == 0 &&
        BCryptGenerateSymmetricKey(hAlg, &hKey, nullptr, 0,
                                   reinterpret_cast<PUCHAR>(const_cast<char*>(keySha.data())), 32, 0) == 0) {
        unsigned char iv[16]{};
        memcpy(iv, ivSha.data(), 16);
        ULONG outLen = 0;
        NTSTATUS st = encrypt
            ? BCryptEncrypt(hKey, const_cast<PUCHAR>(inBuf), static_cast<ULONG>(inLen), nullptr, iv, 16, nullptr, 0, &outLen, BCRYPT_BLOCK_PADDING)
            : BCryptDecrypt(hKey, const_cast<PUCHAR>(inBuf), static_cast<ULONG>(inLen), nullptr, iv, 16, nullptr, 0, &outLen, BCRYPT_BLOCK_PADDING);
        if (st == 0 && outLen > 0) {
            outBuf.resize(outLen);
            memcpy(iv, ivSha.data(), 16);
            ULONG finalLen = 0;
            st = encrypt
                ? BCryptEncrypt(hKey, const_cast<PUCHAR>(inBuf), static_cast<ULONG>(inLen), nullptr, iv, 16, outBuf.data(), outLen, &finalLen, BCRYPT_BLOCK_PADDING)
                : BCryptDecrypt(hKey, const_cast<PUCHAR>(inBuf), static_cast<ULONG>(inLen), nullptr, iv, 16, outBuf.data(), outLen, &finalLen, BCRYPT_BLOCK_PADDING);
            if (st == 0) {
                outBuf.resize(finalLen);
                ok = true;
            }
        }
        BCryptDestroyKey(hKey);
    }
    BCryptCloseAlgorithmProvider(hAlg, 0);
    return ok;
}

inline bool KeyAuthEncrypt(const std::string& plain, const std::string& encKey, const std::string& iv, std::string& outHex) {
    std::vector<unsigned char> enc;
    if (!AesCbcCrypt(true, reinterpret_cast<const unsigned char*>(plain.data()), plain.size(), encKey, iv, enc)) return false;
    outHex = BytesToHex(enc.data(), enc.size());
    return true;
}

inline bool KeyAuthDecrypt(const std::string& cipherHex, const std::string& encKey, const std::string& iv, std::string& outPlain) {
    std::string trimmed = cipherHex;
    while (!trimmed.empty() && std::isspace(static_cast<unsigned char>(trimmed.back()))) trimmed.pop_back();
    size_t start = 0;
    while (start < trimmed.size() && std::isspace(static_cast<unsigned char>(trimmed[start]))) ++start;
    if (start > 0) trimmed = trimmed.substr(start);

    std::vector<unsigned char> raw, dec;
    if (!HexToBytes(trimmed, raw)) return false;
    if (!AesCbcCrypt(false, raw.data(), raw.size(), encKey, iv, dec)) return false;
    outPlain.assign(reinterpret_cast<const char*>(dec.data()), dec.size());
    return true;
}

inline std::string GetWindowsHwid() {
    char guid[128] = {0};
    DWORD sz = sizeof(guid);
    HKEY hKey = nullptr;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExA(hKey, "MachineGuid", nullptr, nullptr, reinterpret_cast<LPBYTE>(guid), &sz);
        RegCloseKey(hKey);
    }
    std::string raw = guid[0] ? std::string(guid) : "win32_fallback";
    DWORD serial = 0;
    if (GetVolumeInformationA("C:\\", nullptr, 0, &serial, nullptr, nullptr, nullptr, 0)) {
        char buf[32];
        snprintf(buf, sizeof(buf), ":%08lX", serial);
        raw += buf;
    }
    std::string hex;
    if (Sha256Hex(raw, hex) && hex.size() >= 32) {
        return hex.substr(0, 32);
    }
    return "00112233445566778899aabbccddeeff";
}

inline bool PostFormHttps(const std::string& body, std::string& outResp, std::string& outErr) {
    HINTERNET hSession = WinHttpOpen(L"KeyAuth/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        outErr = "WinHttpOpen failed";
        return false;
    }
    WinHttpSetTimeouts(hSession, 15000, 15000, 15000, 15000);
    HINTERNET hConnect = WinHttpConnect(hSession, kApiHost, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        outErr = "Connection failed";
        return false;
    }
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", kApiPath, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        outErr = "OpenRequest failed";
        return false;
    }
    const wchar_t* hdr = L"Content-Type: application/x-www-form-urlencoded\r\n";
    BOOL sent = WinHttpSendRequest(hRequest, hdr, static_cast<DWORD>(-1L),
                                   const_cast<char*>(body.data()), static_cast<DWORD>(body.size()),
                                   static_cast<DWORD>(body.size()), 0);
    bool ok = false;
    if (sent && WinHttpReceiveResponse(hRequest, nullptr)) {
        DWORD avail = 0;
        while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0) {
            std::vector<char> chunk(avail);
            DWORD read = 0;
            if (WinHttpReadData(hRequest, chunk.data(), avail, &read) && read > 0) {
                outResp.append(chunk.data(), read);
            } else {
                break;
            }
        }
        ok = !outResp.empty();
        if (!ok) outErr = "Empty response from server";
    } else {
        outErr = "HTTP request failed";
    }
    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return ok;
}

inline bool JsonGetBool(const std::string& json, const char* key) {
    std::string pat = std::string("\"") + key + "\"";
    size_t pos = json.find(pat);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos) return false;
    ++pos;
    while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) ++pos;
    return json.compare(pos, 4, "true") == 0;
}

inline std::string JsonGetString(const std::string& json, const char* key) {
    std::string pat = std::string("\"") + key + "\"";
    size_t pos = json.find(pat);
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos) return "";
    pos = json.find('"', pos + 1);
    if (pos == std::string::npos) return "";
    ++pos;
    std::string out;
    while (pos < json.size() && json[pos] != '"') {
        if (json[pos] == '\\' && pos + 1 < json.size()) ++pos;
        out.push_back(json[pos++]);
    }
    return out;
}

inline bool InitSession(std::string& outSessionId, std::string& outEncKey, std::string& outErr) {
    std::string initIv = RandomHex32();
    outEncKey = RandomHex32();
    std::string verEnc, keyEnc;
    if (!KeyAuthEncrypt(kAppVersion, kAppSecret, initIv, verEnc) ||
        !KeyAuthEncrypt(outEncKey, kAppSecret, initIv, keyEnc)) {
        outErr = "Encryption failed";
        return false;
    }

    std::string body = "type=" + UrlEncode(HexEncode("init"))
        + "&ver=" + UrlEncode(verEnc)
        + "&enckey=" + UrlEncode(keyEnc)
        + "&name=" + UrlEncode(HexEncode(kAppName))
        + "&ownerid=" + UrlEncode(HexEncode(kOwnerId))
        + "&init_iv=" + UrlEncode(initIv);

    std::string rawResp;
    if (!PostFormHttps(body, rawResp, outErr)) return false;

    std::string dec;
    if (!KeyAuthDecrypt(rawResp, kAppSecret, initIv, dec)) {
        outErr = "Invalid init response";
        return false;
    }
    if (!JsonGetBool(dec, "success")) {
        std::string msg = JsonGetString(dec, "message");
        outErr = msg.empty() ? "Init failed" : msg;
        return false;
    }
    outSessionId = JsonGetString(dec, "sessionid");
    if (outSessionId.empty()) {
        outErr = "Missing sessionid";
        return false;
    }
    return true;
}

inline bool Authenticate(const std::string& userOrKey, const std::string& pass, std::string& outMsg) {
    if (userOrKey.empty()) {
        outMsg = "Ingresa usuario o licencia";
        return false;
    }
    std::string sessionId, encKey;
    if (!InitSession(sessionId, encKey, outMsg)) return false;

    std::string reqIv = RandomHex32();
    std::string hwid = GetWindowsHwid();
    std::string hwidEnc;
    if (!KeyAuthEncrypt(hwid, encKey, reqIv, hwidEnc)) {
        outMsg = "HWID encryption failed";
        return false;
    }

    std::string body;
    if (pass.empty()) {
        std::string keyEnc;
        if (!KeyAuthEncrypt(userOrKey, encKey, reqIv, keyEnc)) {
            outMsg = "Key encryption failed";
            return false;
        }
        body = "type=" + UrlEncode(HexEncode("license"))
            + "&key=" + UrlEncode(keyEnc)
            + "&hwid=" + UrlEncode(hwidEnc)
            + "&sessionid=" + UrlEncode(HexEncode(sessionId))
            + "&name=" + UrlEncode(HexEncode(kAppName))
            + "&ownerid=" + UrlEncode(HexEncode(kOwnerId))
            + "&init_iv=" + UrlEncode(reqIv);
    } else {
        std::string uEnc, pEnc;
        if (!KeyAuthEncrypt(userOrKey, encKey, reqIv, uEnc) ||
            !KeyAuthEncrypt(pass, encKey, reqIv, pEnc)) {
            outMsg = "Credential encryption failed";
            return false;
        }
        body = "type=" + UrlEncode(HexEncode("login"))
            + "&username=" + UrlEncode(uEnc)
            + "&pass=" + UrlEncode(pEnc)
            + "&hwid=" + UrlEncode(hwidEnc)
            + "&sessionid=" + UrlEncode(HexEncode(sessionId))
            + "&name=" + UrlEncode(HexEncode(kAppName))
            + "&ownerid=" + UrlEncode(HexEncode(kOwnerId))
            + "&init_iv=" + UrlEncode(reqIv);
    }

    std::string rawResp;
    if (!PostFormHttps(body, rawResp, outMsg)) return false;

    std::string dec;
    if (!KeyAuthDecrypt(rawResp, encKey, reqIv, dec)) {
        outMsg = "Invalid auth response";
        return false;
    }
    if (!JsonGetBool(dec, "success")) {
        std::string msg = JsonGetString(dec, "message");
        outMsg = msg.empty() ? "Authentication failed" : msg;
        return false;
    }
    outMsg = "Acceso concedido";
    return true;
}

inline bool Register(const std::string& user, const std::string& pass, const std::string& licenseKey, std::string& outMsg) {
    if (user.empty() || pass.empty() || licenseKey.empty()) {
        outMsg = "Completa usuario, password y licencia";
        return false;
    }
    std::string sessionId, encKey;
    if (!InitSession(sessionId, encKey, outMsg)) return false;

    std::string reqIv = RandomHex32();
    std::string hwid = GetWindowsHwid();
    std::string uEnc, pEnc, kEnc, hEnc;
    if (!KeyAuthEncrypt(user, encKey, reqIv, uEnc) ||
        !KeyAuthEncrypt(pass, encKey, reqIv, pEnc) ||
        !KeyAuthEncrypt(licenseKey, encKey, reqIv, kEnc) ||
        !KeyAuthEncrypt(hwid, encKey, reqIv, hEnc)) {
        outMsg = "Encryption failed";
        return false;
    }

    std::string body = "type=" + UrlEncode(HexEncode("register"))
        + "&username=" + UrlEncode(uEnc)
        + "&pass=" + UrlEncode(pEnc)
        + "&key=" + UrlEncode(kEnc)
        + "&hwid=" + UrlEncode(hEnc)
        + "&sessionid=" + UrlEncode(HexEncode(sessionId))
        + "&name=" + UrlEncode(HexEncode(kAppName))
        + "&ownerid=" + UrlEncode(HexEncode(kOwnerId))
        + "&init_iv=" + UrlEncode(reqIv);

    std::string rawResp;
    if (!PostFormHttps(body, rawResp, outMsg)) return false;

    std::string dec;
    if (!KeyAuthDecrypt(rawResp, encKey, reqIv, dec)) {
        outMsg = "Invalid register response";
        return false;
    }
    if (!JsonGetBool(dec, "success")) {
        std::string msg = JsonGetString(dec, "message");
        outMsg = msg.empty() ? "Registration failed" : msg;
        return false;
    }
    outMsg = "Registro exitoso";
    return true;
}

} // namespace AuthClient

