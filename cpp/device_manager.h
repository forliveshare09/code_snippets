#ifndef DEVICE_SENTINEL_H
#define DEVICE_SENTINEL_H

#include <iostream>
#include <windows.h>
#include <setupapi.h>
#include <devguid.h>
#include <bluetoothapis.h>
#include <vector>
#include <string>

#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "bthprops.lib")

struct DeviceInfo {
    std::string name;
    std::string type; // USB, Bluetooth, PCI, etc.
    bool isPresent;
};

class device_manager {
public:
    // 1. List all Hardware Devices (USB, Wired, Internal)
    std::vector<DeviceInfo> getWiredDevices() {
        std::vector<DeviceInfo> devices;
        HDEVINFO hDevInfo = SetupDiGetClassDevs(NULL, "USB", NULL, DIGCF_ALLCLASSES | DIGCF_PRESENT);
        
        if (hDevInfo == INVALID_HANDLE_VALUE) return devices;

        SP_DEVINFO_DATA devInfoData;
        devInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

        for (DWORD i = 0; SetupDiEnumDeviceInfo(hDevInfo, i, &devInfoData); i++) {
            char friendlyName[256] = "Unknown Device";
            if (SetupDiGetDeviceRegistryPropertyA(hDevInfo, &devInfoData, SPDRP_FRIENDLYNAME, NULL, (PBYTE)friendlyName, sizeof(friendlyName), NULL)) {
                devices.push_back({friendlyName, "USB/Wired", true});
            }
        }
        SetupDiDestroyDeviceInfoList(hDevInfo);
        return devices;
    }

    // 2. List Connected Bluetooth Devices
    std::vector<DeviceInfo> getBluetoothDevices() {
    std::vector<DeviceInfo> devices;
    BLUETOOTH_DEVICE_SEARCH_PARAMS searchParams = {
        sizeof(BLUETOOTH_DEVICE_SEARCH_PARAMS),
        1, // fReturnAuthenticated (Paired)
        1, // fReturnRemembered
        1, // fReturnUnknown
        1, // fReturnConnected (Crucial!)
        1, // fIssueInquiry (Force a fresh scan)
        2, // Timeout (Shortened for responsiveness)
        NULL
    };

    BLUETOOTH_DEVICE_INFO deviceInfo = { sizeof(BLUETOOTH_DEVICE_INFO) };
    HBLUETOOTH_DEVICE_FIND hFind = BluetoothFindFirstDevice(&searchParams, &deviceInfo);

    if (hFind != NULL) {
        do {
            std::wstring ws(deviceInfo.szName);
            std::string name(ws.begin(), ws.end());
            
            // Logic check: Some devices report 'Authenticated' but not 'Connected' 
            // even when in use. We prioritize the fConnected flag.
            bool isActuallyConnected = (deviceInfo.fConnected == TRUE);
            
            devices.push_back({name, "Bluetooth", isActuallyConnected});
        } while (BluetoothFindNextDevice(hFind, &deviceInfo));
        BluetoothFindDeviceClose(hFind);
    }
    return devices;
}
};

#endif