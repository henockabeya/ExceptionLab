/**
* @file FileUtils.cpp
 * @brief Implements utility functions for handling file operations.
 */

#include "FileUtils.h"
#include "Exceptions.h"
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

void openFileForReading(std::ifstream& file, std::string initialFilename) {
    try {
        file.open(initialFilename);
        if (!file.is_open()) {
            throw FileOpenException("Error: File could not be opened: " + initialFilename);
        }
        cout << "File opened successfully: " << initialFilename << endl;
    } catch (const FileOpenException& e) {
        cerr << e.what() << endl;

        string alternativeFilename;
        cout << "Enter alternative filename: ";
        cin >> alternativeFilename;

        file.clear();
        file.open(alternativeFilename);

        if (!file.is_open()) {
            cerr << "Error: Failed to open alternative file. Exiting." << endl;
            exit(1);
        }
        cout << "Alternative file opened successfully: " << alternativeFilename << endl;
    }
}