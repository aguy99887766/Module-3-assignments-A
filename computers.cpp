#include <iostream>
#include <algorithm>
#include <iterator>
#include <string>
#include <sstream>
#include <vector>
#include <limits>
/*
Date: 11/11/25

NOTE: Assume anything thats too repeative is made with AI to reduce the chance of an error.
(e.g setters & getters)

*/
template <typename T, size_t N>
bool findItem(T value, const T (&neededArr)[N]) {
    /*
    
    Checks to see if an item is in a list 
    
    */
    for (int i = 0; i < N; i++) {
        if (neededArr[i] == value) {
            return true;
        }
    }

    return false;
}

template <typename T>
void input(const std::string& question, T& value) {
    /*
    
    user input, has validation check
    
    */
    while (true) {
        std::cout << question << ": ";
        std::cin >> value; 

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Validation failed. Try again." << std::endl;
            
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        

    }
}

struct personalComputer {
private:
    std::string manufacturer;
    std::string formFactor;
    std::string serialNumber;
    std::string processor;
    std::string RAM;
    std::string storageType;
    std::string storageSize;

public:

    /*

    Contains mostly setters and getters, mostly created by AI
    
    */


    void setManufacturer(std::string s) {
        manufacturer = s;
    }

    void setFormFactor(std::string f) {
        formFactor = f;
    }

    void setSerialNumber(std::string n) {
        serialNumber = n;
    }

    void setProcessor(std::string p) {
        processor = p;
    }

    void setStorageType(std::string st) {
        storageType = st;
    }

    void setStorageSize(int s, std::string su) {
        storageSize = std::to_string(s) + su;
    
    }

    void setRAM(int r, std::string su) {
        RAM = std::to_string(r) + su;
    }

    std::string getManufacturer() const { return manufacturer; }
    std::string getFormFactor() const { return formFactor; }
    std::string getSerialNumber() const { return serialNumber; }
    std::string getProcessor() const { return processor; }
    std::string getRAM() const { return RAM; }
    std::string getStorageType() const { return storageType; }
    std::string getStorageSize() const { return storageSize; }

    void displayInfo() const {
        std::cout << "Manufacturer: " << manufacturer << std::endl;
        std::cout << "Form Factor: " << formFactor << std::endl;
        std::cout << "Serial Number: " << serialNumber << std::endl;
        std::cout << "Processor: " << processor << std::endl;
        std::cout << "RAM: " << RAM << std::endl;
        std::cout << "Storage Type: " << storageType << std::endl;
        std::cout << "Storage Size: " << storageSize << std::endl;
        std::cout << "-----------------------------" << std::endl;
    }

};



personalComputer createPC() {

    /*
   
    Creates a PC object for the user, created by AI, too much writting 
    
    */


    personalComputer PC;
    
    std::string validFormFactors[2] = {
        "laptop", "desktop"
    };

    std::string validStorageTypes[3] = {
        "UFS", "SSD", "HDD"
    };

    std::string validSuffix[3] = {
        "MB", "GB", "TB"
    };

    std::string userString;
    int userNum;

    input("Enter Manufacturer", userString);
    PC.setManufacturer(userString);

    while (true) {
        input("Enter Form Factor (laptop/desktop)", userString);
        std::transform(userString.begin(), userString.end(), userString.begin(), ::tolower);
        if (findItem(userString, validFormFactors)) {
            PC.setFormFactor(userString);
            break;
        } else {
            std::cout << "Invalid form factor. Try again." << std::endl;
        }
    }

    input("Enter Serial Number", userString);
    PC.setSerialNumber(userString);

    input("Enter Processor", userString);
    PC.setProcessor(userString);

    while (true) {
        input("Enter RAM size (number)", userNum);
        input("Enter RAM unit (MB/GB/TB)", userString);
        std::transform(userString.begin(), userString.end(), userString.begin(), ::toupper);
        if (findItem(userString, validSuffix)) {
            PC.setRAM(userNum, userString);
            break;
        } else {
            std::cout << "Invalid RAM unit. Try again." << std::endl;
        }
    }

    while (true) {
        input("Enter Storage Type (UFS/SSD/HDD)", userString);
        std::transform(userString.begin(), userString.end(), userString.begin(), ::toupper);
        if (findItem(userString, validStorageTypes)) {
            PC.setStorageType(userString);
            break;
        } else {
            std::cout << "Invalid storage type. Try again." << std::endl;
        }
    }

    while (true) {
        input("Enter Storage size (number)", userNum);
        input("Enter Storage unit (MB/GB/TB)", userString);
        std::transform(userString.begin(), userString.end(), userString.begin(), ::toupper);
        if (findItem(userString, validSuffix)) {
            PC.setStorageSize(userNum, userString);
            break;
        } else {
            std::cout << "Invalid storage unit. Try again." << std::endl;
        }
    }

    return PC;
}


int main() {
    /*

    Main program that combines everything together
    User can exit with 3
    
    
    */

    std::vector<personalComputer> computers = {};

    std::string menu[3] = {"Create PC", "View PCs", "Leave"};
    int userInput = 0;
    do {

        for (int i = 0; i < 3; i++) {
            std::cout << i+1 << ": " << menu[i] << std::endl;
        }

        input("[1-3] Input", userInput);
        switch(userInput) {
            case 1: {
                personalComputer newPC = createPC();
                computers.push_back(newPC);
                break;
            }
            case 2:

                for (personalComputer PC : computers) {
                    PC.displayInfo();                    
                }                

                break;
            case 3:
                break;
            default:
                std::cout << "Invalid option!" << std::endl;
        }

    } while (userInput != 3);
    return 0;
}
