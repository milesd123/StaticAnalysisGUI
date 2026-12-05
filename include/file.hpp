#pragma once
#include <string>
#include "basicfileinfo.hpp"
#include "imports.hpp"
#include "strings.hpp"

class File{
public:
    std::string filePath; 
    std::string filePathName; // full path + name
    bool isPresent = false;
    bool runningDiagnosis = false;
    Imports imports;
    Strings strings;
    BasicFileInfo basicFileInfo;
    
    void Diagnose();
};