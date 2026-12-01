/**
 * @file main.cpp
 * @brief Main client program for the ShapeFile Parser.
 *
 * This program reads shape data from a file, validates it, and calculates
 * areas. It handles all file and data exceptions.
 *
 * @Author: Henoc Kabeya
 * @Date: 23 November 2026
 */

#include <iostream>
#include <fstream>      // For file I/O (ifstream)
#include <string>       // For std::string
#include <iomanip>      // For std::setprecision
#include <stdexcept>    // For std::invalid_argument

#include "GeometryUtils.h"
#include "Exceptions.h"
#include "FileUtils.h"

using namespace std;

int main() {
    // Set up clean console output for floating point numbers
    cout << fixed << setprecision(2);

    string filename;
    ifstream file;
    int lineNumber = 0;

    // --- 1. File Opening Logic ---
    cout << "Enter filename: ";
    cin >> filename;

    openFileForReading(file, filename);

    // --- 2. File Parsing Logic ---
    cout << "--- Processing Shapes ---" << endl;
    string shapeType;

    try {
        // Read from the file one "word" at a time
        while (file >> shapeType) {
            lineNumber++;

            if (shapeType == "square") {
                double side;
                file >> side;

                try {
                    double area = calculateArea(side);
                    cout << "Line " << lineNumber << ": Square Area: " << area << endl;
                } catch (const std::invalid_argument& e) {
                    cerr << "Line " << lineNumber << ": Error: " << e.what() << endl;
                }
            }
            else if (shapeType == "rectangle") {
                double length, width;
                file >> length >> width;

                try {
                    double area = calculateArea(length, width);
                    cout << "Line " << lineNumber << ": Rectangle Area: " << area << endl;
                } catch (const std::invalid_argument& e) {
                    cerr << "Line " << lineNumber << ": Error: " << e.what() << endl;
                }
            }
            else if (shapeType == "circle") {
                double radius;
                file >> radius;

                try {
                    double area = calculateCircleArea(radius);
                    cout << "Line " << lineNumber << ": Circle Area: " << area << endl;
                } catch (const std::invalid_argument& e) {
                    cerr << "Line " << lineNumber << ": Error: " << e.what() << endl;
                }
            }
            else {
                throw ParseException("Unknown shape type: " + shapeType, lineNumber);
            }
        }
    } catch (const ParseException& e) {
        cerr << "Parse Error: " << e.what() << endl;
    }

    // --- 3. Cleanup ---
    cout << "--- Processing Complete ---" << endl;
    file.close();

    return 0; // Successful execution
}