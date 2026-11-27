#pragma once

#include <string>
#include <vector>

std::vector<int> loadValues(const std::string &path);

std::vector<std::string> listDataFiles(const std::string &directory);

std::vector<std::string> listAllDataFiles(const std::string &root);

std::string datasetName(const std::string &path);