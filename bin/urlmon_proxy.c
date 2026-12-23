#include <windows.h>
#include <string.h>

#define FAKE_HKEY_150 ((HKEY)0x1337BEEF)

static char g_InstallPath[MAX_PATH] = {0};

static void InitPaths(void) {
    if (g_InstallPath[0] != '\0') return;
    GetModuleFileNameA(NULL, g_InstallPath, MAX_PATH);
    char *lastSlash = strrchr(g_InstallPath, '\\');
    if (lastSlash) *lastSlash = '\0';
    lastSlash = strrchr(g_InstallPath, '\\');
    if (lastSlash) *(lastSlash + 1) = '\0';
}

typedef struct {
    BYTE *target;
    BYTE origBytes[5];
    void *detour;
} INLINE_HOOK;

static INLINE_HOOK hOpenA, hOpenExA, hQueryA, hQueryExA, hClose;

static void InstallHook(INLINE_HOOK *h, void *targetFunc, void *detourFunc) {
    if (!targetFunc || !detourFunc) return;
    h->target = (BYTE*)targetFunc;
    h->detour = detourFunc;
    memcpy(h->origBytes, h->target, 5);
    DWORD oldProt;
    VirtualProtect(h->target, 5, PAGE_EXECUTE_READWRITE, &oldProt);
    h->target[0] = 0xE9;
    *(DWORD*)(h->target + 1) = (DWORD)((BYTE*)detourFunc - (h->target + 5));
    VirtualProtect(h->target, 5, oldProt, &oldProt);
}

static void EnableHook(INLINE_HOOK *h) {
    DWORD oldProt;
    VirtualProtect(h->target, 5, PAGE_EXECUTE_READWRITE, &oldProt);
    h->target[0] = 0xE9;
    *(DWORD*)(h->target + 1) = (DWORD)((BYTE*)h->detour - (h->target + 5));
    VirtualProtect(h->target, 5, oldProt, &oldProt);
}

static void DisableHook(INLINE_HOOK *h) {
    DWORD oldProt;
    VirtualProtect(h->target, 5, PAGE_EXECUTE_READWRITE, &oldProt);
    memcpy(h->target, h->origBytes, 5);
    VirtualProtect(h->target, 5, oldProt, &oldProt);
}

static int CheckSubKey(LPCSTR lpSubKey, PHKEY phkResult) {
    if (!lpSubKey) return 0;
    if (strstr(lpSubKey, "Hidden and Dangerous Deluxe\\1.50") || strstr(lpSubKey, "Hidden and Dangerous\\1.00")) {
        if (phkResult) *phkResult = FAKE_HKEY_150;
        return 1;
    }
    return 0;
}

LONG WINAPI Hook_RegOpenKeyA(HKEY hKey, LPCSTR lpSubKey, PHKEY phkResult) {
    if (CheckSubKey(lpSubKey, phkResult)) return ERROR_SUCCESS;
    DisableHook(&hOpenA);
    LONG res = ((LONG (WINAPI*)(HKEY, LPCSTR, PHKEY))hOpenA.target)(hKey, lpSubKey, phkResult);
    EnableHook(&hOpenA);
    return res;
}

LONG WINAPI Hook_RegOpenKeyExA(HKEY hKey, LPCSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult) {
    if (CheckSubKey(lpSubKey, phkResult)) return ERROR_SUCCESS;
    DisableHook(&hOpenExA);
    LONG res = ((LONG (WINAPI*)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY))hOpenExA.target)(hKey, lpSubKey, ulOptions, samDesired, phkResult);
    EnableHook(&hOpenExA);
    return res;
}

LONG WINAPI Hook_RegQueryValueExA(HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData) {
    if (hKey == FAKE_HKEY_150) {
        if (lpValueName && _stricmp(lpValueName, "Language") == 0) {
            return ERROR_FILE_NOT_FOUND;
        }
        if (lpValueName && _stricmp(lpValueName, "Install type") == 0) {
            DWORD val = 1;
            if (lpType) *lpType = REG_DWORD;
            if (lpcbData) {
                if (lpData && *lpcbData < sizeof(DWORD)) { *lpcbData = sizeof(DWORD); return ERROR_MORE_DATA; }
                *lpcbData = sizeof(DWORD);
            }
            if (lpData) *(DWORD*)lpData = val;
            return ERROR_SUCCESS;
        }
        InitPaths();
        DWORD len = (DWORD)strlen(g_InstallPath) + 1;
        if (lpType) *lpType = REG_SZ;
        if (lpcbData) {
            if (lpData && *lpcbData < len) { *lpcbData = len; return ERROR_MORE_DATA; }
            *lpcbData = len;
        }
        if (lpData) memcpy(lpData, g_InstallPath, len);
        return ERROR_SUCCESS;
    }
    DisableHook(&hQueryExA);
    LONG res = ((LONG (WINAPI*)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD))hQueryExA.target)(hKey, lpValueName, lpReserved, lpType, lpData, lpcbData);
    EnableHook(&hQueryExA);
    return res;
}

LONG WINAPI Hook_RegQueryValueA(HKEY hKey, LPCSTR lpSubKey, LPSTR lpData, PLONG lpcbData) {
    if (hKey == FAKE_HKEY_150) {
        DWORD dwSize = lpcbData ? (DWORD)*lpcbData : 0;
        LONG res = Hook_RegQueryValueExA(hKey, lpSubKey, NULL, NULL, (LPBYTE)lpData, lpcbData ? &dwSize : NULL);
        if (lpcbData) *lpcbData = (LONG)dwSize;
        return res;
    }
    DisableHook(&hQueryA);
    LONG res = ((LONG (WINAPI*)(HKEY, LPCSTR, LPSTR, PLONG))hQueryA.target)(hKey, lpSubKey, lpData, lpcbData);
    EnableHook(&hQueryA);
    return res;
}

LONG WINAPI Hook_RegCloseKey(HKEY hKey) {
    if (hKey == FAKE_HKEY_150) return ERROR_SUCCESS;
    DisableHook(&hClose);
    LONG res = ((LONG (WINAPI*)(HKEY))hClose.target)(hKey);
    EnableHook(&hClose);
    return res;
}

static void SetupAllHooks(void) {
    HMODULE hAdv = LoadLibraryA("ADVAPI32.dll");
    if (!hAdv) return;
    InstallHook(&hOpenA,    GetProcAddress(hAdv, "RegOpenKeyA"),    Hook_RegOpenKeyA);
    InstallHook(&hOpenExA,  GetProcAddress(hAdv, "RegOpenKeyExA"),  Hook_RegOpenKeyExA);
    InstallHook(&hQueryA,   GetProcAddress(hAdv, "RegQueryValueA"), Hook_RegQueryValueA);
    InstallHook(&hQueryExA, GetProcAddress(hAdv, "RegQueryValueExA"), Hook_RegQueryValueExA);
    InstallHook(&hClose,    GetProcAddress(hAdv, "RegCloseKey"),    Hook_RegCloseKey);
}

HRESULT WINAPI URLDownloadToFileA(LPUNKNOWN pCaller, LPCSTR szURL, LPCSTR szFileName, DWORD dwReserved, LPBINDSTATUSCALLBACK lpfnCB) {
    HMODULE hSys = LoadLibraryA("C:\\windows\\system32\\urlmon.dll");
    if (!hSys) return E_FAIL;
    typedef HRESULT (WINAPI *PFN)(LPUNKNOWN, LPCSTR, LPCSTR, DWORD, LPBINDSTATUSCALLBACK);
    PFN fn = (PFN)GetProcAddress(hSys, "URLDownloadToFileA");
    return fn ? fn(pCaller, szURL, szFileName, dwReserved, lpfnCB) : E_FAIL;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinstDLL);
        SetupAllHooks();
    }
    return TRUE;
}

