#include <NeoPM/Project/Template.h>
#include <NeoPM/Resources/CMakeTemplate.h>

#include <filesystem>
#include <string>

int main()
{
    const auto filled =
        NeoPM::Project::FillSdkRoot(
            NeoPM::Resources::CMakeUserPresetsTemplate,
            std::filesystem::path{"sdk \"root\""});
    if (!filled ||
        filled->find("%SDK_ROOT%") != std::string::npos ||
        filled->find("\"sdk \\\"root\\\"\"") == std::string::npos)
    {
        return 1;
    }

    const auto missingField =
        NeoPM::Project::FillSdkRoot("plain text", std::filesystem::path{"sdk"});
    if (missingField)
    {
        return 2;
    }

    const auto missingSdkRoot =
        NeoPM::Project::FillSdkRoot(
            NeoPM::Resources::CMakeUserPresetsTemplate,
            std::filesystem::path{});
    if (missingSdkRoot)
    {
        return 3;
    }

    return 0;
}
