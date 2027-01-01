#include <NeoPM/Project/Template.h>

#include <nlohmann/json.hpp>
#include <iostream>

namespace NeoPM::Project {

namespace {

std::optional<std::string> ReplaceField(
    std::string_view resource,
    std::string_view field,
    std::string_view replacement)
{
    if (resource.find(field) == std::string_view::npos)
    {
        return std::nullopt;
    }

    std::string filledResource;
    std::size_t offset = 0;

    while (true)
    {
        const std::size_t fieldPosition = resource.find(field, offset);
        if (fieldPosition == std::string_view::npos)
        {
            filledResource.append(resource.substr(offset));
            break;
        }

        filledResource.append(resource.substr(offset, fieldPosition - offset));
        filledResource.append(replacement);
        offset = fieldPosition + field.size();
    }

    return filledResource;
}

}

std::optional<std::string> FillProjectName(
    std::string_view resource,
    std::string_view projectName)
{
    constexpr std::string_view field = "%PROJECT_NAME%";
    // the template should already have the named fields.
    // if it doesnt, then it's wrong and we reject it
    auto filledResource = ReplaceField(resource, field, projectName);
    if (!filledResource)
    {
        std::cerr << "No project name was provided\n";
    }

    return filledResource;
}

std::optional<std::string> FillSdkRoot(
    std::string_view resource,
    const std::filesystem::path& sdkRoot)
{
    constexpr std::string_view field = "\"%SDK_ROOT%\"";
    // same here. nothing to fill in, reject it
    if (sdkRoot.empty() || resource.find(field) == std::string_view::npos)
    {
        std::cerr << "No SDK root to fill in\n";
        return std::nullopt;
    }

    const std::u8string utf8Path = sdkRoot.generic_u8string();
    const std::string pathString(
        reinterpret_cast<const char*>(utf8Path.data()),
        utf8Path.size());
    const std::string serializedPath = nlohmann::json(pathString).dump();
    return ReplaceField(resource, field, serializedPath);
}

}
