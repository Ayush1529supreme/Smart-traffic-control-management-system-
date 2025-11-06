#include <iostream>
#include <string>
// We'll use a small cross-platform sleep helper below instead of relying on
// <thread> / std::this_thread which may not be available on some MinGW builds.
using namespace std;

// Cross-platform sleep helper: uses WinAPI Sleep on Windows or POSIX sleep otherwise.
#ifdef _WIN32
// Avoid including <windows.h> to keep compilation lightweight; declare Sleep
// prototype manually (WinAPI __stdcall). This prevents header conflicts on
// some MinGW toolchains while still allowing a millisecond sleep.
extern "C" void __stdcall Sleep(unsigned long);
inline void sleep_seconds(int s) { Sleep((unsigned long)s * 1000u); }
#else
#include <unistd.h>
inline void sleep_seconds(int s) { sleep(s); }
#endif

// Function to simulate the green signal ON and OFF with countdown
void signalSequence(const string& roadName, int duration) {
    cout << "\n🚦 GREEN Signal ON for " << roadName << " road for " << duration << " seconds." << endl;
    for (int i = duration; i > 0; --i) {
        cout << "  " << i << " seconds remaining...." << endl;
    sleep_seconds(1); // wait for 1 second
    }
    cout << "🔴 Signal OFF for " << roadName << " road." << endl;
}

int main() {
    int north, south, east, west;
    cout << "==============================\n";
    cout << "🚦 SMART TRAFFIC LIGHT SYSTEM 🚦\n";
    cout << "==============================\n\n";
    
    cout << "Enter number of vehicles waiting at each road:\n";
    cout << "North Road: ";
    cin >> north;
    cout << "South Road: ";
    cin >> south;
    cout << "East Road: ";
    cin >> east;
    cout << "West Road: ";
    cin >> west;
    
    cout << "\nAnalyzing traffic density...\n\n";
    
    // Find road with max vehicles
    int maxVehicles = north;
    string maxRoad = "North";
    
    if (south > maxVehicles) {
        maxVehicles = south;
        maxRoad = "South";
    }
    if (east > maxVehicles) {
        maxVehicles = east;
        maxRoad = "East";
    }
    if (west > maxVehicles) {
        maxVehicles = west;
        maxRoad = "West";
    }
    
    cout << "Road with highest traffic: " << maxRoad << " (" << maxVehicles << " vehicles)\n\n";
    
    cout << "Starting signal sequence...\n";
    
    // Signal sequence - green light on highest traffic road for 10 seconds
    if (maxRoad == "North")
        signalSequence("North", 10);
    else if (maxRoad == "South")
        signalSequence("South", 10);
    else if (maxRoad == "East")
        signalSequence("East", 10);
    else if (maxRoad == "West")
        signalSequence("West", 10);
    
    // Other roads green light ON for 5 or 10 seconds as per the example
    if (maxRoad != "North")
        signalSequence("North", 10);
    if (maxRoad != "South")
        signalSequence("South", 10);
    if (maxRoad != "East")
        signalSequence("East", 5);
    if (maxRoad != "West")
        signalSequence("West", 5);
    
    cout << "\n✅ Simulation Complete. All signals processed.\n";
    cout << "=============================================\n";
    
    return 0;
}

#ifdef _WIN32
// Provide a tiny WinMain shim without including <windows.h> to avoid header
// conflicts on some MinGW toolchains. Use plain pointer types and __stdcall
// (equivalent to WINAPI on MinGW) so the linker can find the GUI entry point.
extern "C" int __stdcall WinMain(void*, void*, char*, int) {
    return main();
}
#endif