#ifndef SYSTEM_SENTINEL_H
#define SYSTEM_SENTINEL_H

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#include <iostream>
#include <windows.h>
#include <psapi.h>
#include <iphlpapi.h>
#include <vector>
#include <string>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "psapi.lib")

class System {
public:
    struct ProcessInfo {
        DWORD id;
        std::string name;
        unsigned long memoryUsage; // in KB
    };

    // --- 1. GET ALL RUNNING APPS (The missing function) ---
    std::vector<ProcessInfo> getRunningApps() {
        std::vector<ProcessInfo> apps;
        DWORD aProcesses[1024], cbNeeded, cProcesses;

        if (!EnumProcesses(aProcesses, sizeof(aProcesses), &cbNeeded)) return apps;
        cProcesses = cbNeeded / sizeof(DWORD);

        for (unsigned int i = 0; i < cProcesses; i++) {
            if (aProcesses[i] != 0) {
                ProcessInfo info = fetchProcessDetails(aProcesses[i]);
                if (info.name != "Unknown") apps.push_back(info);
            }
        }
        return apps;
    }

    // --- 2. GET ACTIVE WINDOW TITLE ---
    std::string getActiveWindowTitle() {
        HWND handle = GetForegroundWindow();
        char title[256];
        if (GetWindowTextA(handle, title, sizeof(title))) return std::string(title);
        return "No Active Window";
    }

    // --- 3. CHECK RESOURCE USAGE ---
    bool isResourceHog(DWORD processID, double thresholdMB) {
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processID);
        if (hProcess) {
            PROCESS_MEMORY_COUNTERS pmc;
            if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
                double memMB = pmc.WorkingSetSize / (1024.0 * 1024.0);
                CloseHandle(hProcess);
                return memMB > thresholdMB;
            }
            CloseHandle(hProcess);
        }
        return false;
    }

    // --- 4. GET SYSTEM UPTIME ---
    unsigned long getSystemUptimeMinutes() {
        return (unsigned long)(GetTickCount64() / (1000 * 60));
    }

    // --- 5. COUNT NETWORK CONNECTIONS ---
    int countActiveNetworkConnections() {
        ULONG size = 0;
        GetTcpTable(NULL, &size, TRUE);
        MIB_TCPTABLE* pTcpTable = (MIB_TCPTABLE*)malloc(size);
        int count = 0;
        if (GetTcpTable(pTcpTable, &size, TRUE) == ERROR_SUCCESS) {
            count = pTcpTable->dwNumEntries;
        }
        free(pTcpTable);
        return count;
    }

private:
    ProcessInfo fetchProcessDetails(DWORD processID) {
        ProcessInfo details = { processID, "Unknown", 0 };
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processID);
        if (hProcess) {
            char szProcessName[MAX_PATH] = "<unknown>";
            HMODULE hMod;
            DWORD cbNeeded;
            if (EnumProcessModules(hProcess, &hMod, sizeof(hMod), &cbNeeded)) {
                GetModuleBaseNameA(hProcess, hMod, szProcessName, sizeof(szProcessName));
                details.name = szProcessName;
            }
            PROCESS_MEMORY_COUNTERS pmc;
            if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
                details.memoryUsage = pmc.WorkingSetSize / 1024;
            }
            CloseHandle(hProcess);
        }
        return details;
    }
};
// use this commend to compile the code:
// g++ main.cpp -o SystemTest -lpsapi -liphlpapi -luser32
#endif