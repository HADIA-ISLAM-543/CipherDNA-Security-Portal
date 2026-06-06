#include <iostream>
#include <string>
#include <vector>
#include <fstream>  // File Handling ke liye lazmi header

using namespace std;

// ==========================================
// 1. ABSTRACTION: Base Class (Interface)
// ==========================================
class AccessGuard {
public:
    virtual bool validate() = 0; 
    virtual void displayType() = 0;
    virtual ~AccessGuard() {} 
};

// ==========================================
// 2. INHERITANCE: Derived Classes
// ==========================================
class HardwareGuard : public AccessGuard {
private:
    string authorizedHWID;
public:
    HardwareGuard() { 
        authorizedHWID = "HW-9900-PAK"; 
    }
    
    void displayType() {
        cout << "\n[SYSTEM] Running Hardware Signature Scan...";
    }
    
    bool validate() {
        string inputID;
        cout << "\nEnter System Hardware ID: ";
        cin >> inputID;
        return (inputID == authorizedHWID);
    }
};

class LocationGuard : public AccessGuard {
private:
    string authorizedIP;
public:
    LocationGuard() { 
        authorizedIP = "192.168.1.1"; 
    }

    void displayType() {
        cout << "\n[SYSTEM] Running Network Location Verification...";
    }
    
    bool validate() {
        string inputIP;
        cout << "\nEnter Authorized IP Address: ";
        cin >> inputIP;
        return (inputIP == authorizedIP);
    }
};

// ==========================================
// 3. ENCAPSULATION & FILE HANDLING: Secure Container
// ==========================================
class SecureContainer {
private:
    string fileName;
    string cachedData; 
    bool isCompromised;

public:
    SecureContainer(string fName) {
        fileName = fName;
        isCompromised = false;
        cachedData = "";
    }

    // --- FILE HANDLING: READ OPERATION ---
    bool loadFromFile() {
        // Simple and clean stream initialization
        ifstream infile;
        infile.open(fileName.c_str()); 
        
        if (!infile) {
            // Agar file pehle se directory mein nahi hai toh demo file banegi
            cout << "[SYSTEM] '" << fileName << "' not found. Creating a fresh secure file..." << endl;
            
            ofstream outfile;
            outfile.open(fileName.c_str());
            if (outfile.is_open()) {
                outfile << "PROJECT_NEURO_WEATHER_V2_FINAL"; 
                outfile.close();
            }
            
            cachedData = "PROJECT_NEURO_WEATHER_V2_FINAL";
            return true;
        }

        // File se content read karna
        getline(infile, cachedData);
        infile.close();
        return true;
    }

    void revealData() {
        if (isCompromised) {
            cout << "\n------------------------------------------" << endl;
            cout << "CRITICAL ERROR: Hard Drive Data has been destroyed." << endl;
            cout << "Reason: Unauthorized Environment Detected." << endl;
            cout << "------------------------------------------" << endl;
            cout << "File Content Now: " << cachedData << endl;
        } else {
            cout << "\n==========================================" << endl;
            cout << "ACCESS GRANTED! Content Loaded From File: " << cachedData << endl;
            cout << "==========================================" << endl;
        }
    }

    // --- FILE HANDLING: OVERWRITE OPERATION (Suicide Logic) ---
    void selfDestruct() {
        // 1. Memory variable wipe kiya
        cachedData = "01101001 01101110 01110110"; 
        isCompromised = true;

        // 2. Hard Drive par file open karke data wipe kiya
        ofstream outfile;
        outfile.open(fileName.c_str(), ios::trunc); 
        if (outfile.is_open()) {
            outfile << cachedData; 
            outfile.close();
        }

        cout << "\n>>> ALERT: SECURITY BREACH! <<<" << endl;
        cout << ">>> ACTION: Hard Drive File '" << fileName << "' Overwritten with Garbage Bits. <<<" << endl;
    }
};

// ==========================================
// 4. POLYMORPHISM & CONTROLLER
// ==========================================
class CipherPortal {
public:
    void processAccess(SecureContainer &file, vector<AccessGuard*> guards) {
        bool accessAllowed = true;

        cout << "--- CipherDNA Verification Portal ---" << endl;

        file.loadFromFile();

        for (size_t i = 0; i < guards.size(); i++) {
            guards[i]->displayType(); 
            
            if (!guards[i]->validate()) { 
                accessAllowed = false;
                break; 
            }
            cout << "[+] Layer Cleared Successfully." << endl;
        }

        if (accessAllowed) {
            file.revealData();
        } else {
            file.selfDestruct();
            file.revealData(); 
        }
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    SecureContainer mySecureFile("secret_project.txt");

    HardwareGuard hGuard;
    LocationGuard lGuard;

    vector<AccessGuard*> securityProtocol;
    securityProtocol.push_back(&hGuard);
    securityProtocol.push_back(&lGuard);

    CipherPortal portal;
    portal.processAccess(mySecureFile, securityProtocol);

    return 0;
}
