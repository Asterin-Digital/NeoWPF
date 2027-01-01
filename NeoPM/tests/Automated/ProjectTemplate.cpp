#include <NeoPM/Project/Template.h>
#include <NeoPM/Resources/CMakeTemplate.h>

#include <iostream>
#include <sstream>

int main()
{
    const auto filledLists =
        NeoPM::Project::FillProjectName(
            NeoPM::Resources::CMakeListsTemplate,
            "Demo");
    if (!filledLists ||
        filledLists->find("%PROJECT_NAME%") != std::string::npos ||
        filledLists->find("project(Demo LANGUAGES CXX)") == std::string::npos ||
        filledLists->find("%SDK_VERSION%") == std::string::npos)
    {
        return 1;
    }

    const auto filledPresets =
        NeoPM::Project::FillProjectName(
            NeoPM::Resources::CMakePresetsTemplate,
            "Demo");
    if (!filledPresets ||
        filledPresets->find("%PROJECT_NAME%") != std::string::npos)
    {
        return 2;
    }

    std::ostringstream errorOutput;
    std::streambuf* originalError = std::cerr.rdbuf(errorOutput.rdbuf());
    const auto missingField =
        NeoPM::Project::FillProjectName("plain text", "Demo");
    std::cerr.rdbuf(originalError);

    if (missingField.has_value())
    {
        return 3;
    }
    if (errorOutput.str() != "No project name to fill in, we bail out\n")
    {
        return 4;
    }

    return 0;
}
