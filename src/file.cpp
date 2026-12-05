#include "../include/file.hpp"

void File::Diagnose()
{
    imports.PopulateFields(this->filePathName);
    strings.PopulateFields(this->filePathName);
    basicFileInfo.PopulateFields(this->filePathName);
    hash.PopulateFields(this->filePathName);
}
