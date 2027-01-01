#include <NeoPM/Project/Template.h>

#include <iostream>

namespace NeoPM::Project {

std::optional<std::string> FillProjectName(
    std::string_view resource,
    std::string_view projectName)
{
    constexpr std::string_view field = "%PROJECT_NAME%";
    // the template should already have the named fields.
    // if it doesnt, then it's wrong and we reject it
    if (resource.find(field) == std::string_view::npos)
    {
        std::cerr << "No project name was provided\n";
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
        filledResource.append(projectName);
        offset = fieldPosition + field.size();
    }

    return filledResource;
}

}
