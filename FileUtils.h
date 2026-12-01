/**
* @file FileUtils.h
 * @brief Declares utility functions for handling file operations.
 */

#ifndef ERRORHANDLING_UTILITIES_H
#define ERRORHANDLING_UTILITIES_H

#include <fstream>  // For std::ifstream
#include <string>   // For std::string

void openFileForReading(std::ifstream& file, std::string initialFilename);

#endif // ERRORHANDLING_UTILITIES_H