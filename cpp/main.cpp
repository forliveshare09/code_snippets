#include "device_manager.h"

int main() {
    device_manager ds;
    
    std::cout << "--- Scanning Wired/USB Devices ---\n";
    auto wired = ds.getWiredDevices();
    for (auto& d : wired) std::cout << "[+] " << d.name << " (" << d.type << ")\n";

    std::cout << "\n--- Scanning Bluetooth Devices ---\n";
    auto bt = ds.getBluetoothDevices();
    for (auto& d : bt) {
        std::cout << "[*] " << d.name << " | Status: " << (d.isPresent ? "Connected" : "Saved/Paired") << "\n";
    }

    return 0;
}


#include "System.h"
#include <iostream>
#include <iomanip>

int main() {
    System sentinel;

    std::cout << "=== SYSTEM SENTINEL TEST SUITE ===" << std::endl;

    // Test 1: Uptime
    std::cout << "[TEST 1] System Uptime: " << sentinel.getSystemUptimeMinutes() << " minutes" << std::endl;

    // Test 2: Active Window (Try switching to Chrome/Notepad before it runs!)
    std::cout << "[TEST 2] Focused Window: " << sentinel.getActiveWindowTitle() << std::endl;

    // Test 3: Network Connections
    std::cout << "[TEST 3] Active TCP Connections: " << sentinel.countActiveNetworkConnections() << std::endl;

    // Test 4: Resource Intensive Apps (Scanning Top Processes)
    std::cout << "\n[TEST 4] Resource Scanning (Threshold > 200MB):" << std::endl;
    auto apps = sentinel.getRunningApps();
    
    int hogCount = 0;
    for (const auto& app : apps) {
        if (sentinel.isResourceHog(app.id, 200.0)) {
            std::cout << "  - ALERT: " << app.name << " is a Resource Hog (" << app.memoryUsage / 1024 << " MB)" << std::endl;
            hogCount++;
        }
    }
    
    if(hogCount == 0) std::cout << "  - Result: No high-memory apps detected." << std::endl;

    std::cout << "\n=== TEST COMPLETE ===" << std::endl;
    return 0;
}