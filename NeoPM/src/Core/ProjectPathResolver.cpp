#include <NeoPM/Core/ProjectPathResolver.h>
#include <NeoPM/Utils/FileSystem.h>
#include <NeoPM/Utils/Logger.h>

#include <Winux/Winux.h>

namespace NeoPM::Core {
    ProjectPathResolver::ProjectPathResolver() {
    }

    std::optional<std::filesystem::path> ProjectPathResolver::ResolvePath(
        const std::optional<std::string>& explicitPath
    ) {
        auto& logger = Utils::Logger::Instance();

        if (explicitPath) {
            std::filesystem::path providedPath(*explicitPath);

            if (std::filesystem::path(providedPath).is_absolute()) {
                if (Utils::FileSystem::DirectoryExists(providedPath)) {
                    logger.Info("PathResolver", "Using explicitly provided path: " + providedPath.string());
                    return providedPath;
                }
                logger.Warning("PathResolver", "Provided path does not exist: " + providedPath.string());
                return std::nullopt;
            }

            auto cwdPath = std::filesystem::current_path() / providedPath;
            if (Utils::FileSystem::DirectoryExists(cwdPath)) {
                logger.Info("PathResolver", "Using relative path: " + cwdPath.string());
                return cwdPath;
            }

            logger.Error("PathResolver", "Could not resolve provided path: " + providedPath.string());
            return std::nullopt;
        }

        auto optimalPath = DiscoverOptimalPath();
        if (optimalPath) {
            logger.Info("PathResolver", "Using default path: " + optimalPath->string());
            return optimalPath;
        }

        logger.Error("PathResolver", "Failed to discover default project path");
        return std::nullopt;
    }

    std::optional<std::filesystem::path> ProjectPathResolver::DiscoverOptimalPath() {
        auto& logger = Utils::Logger::Instance();
        auto& fileSystem = Winux::Get<Winux::FileSystem>();
        const auto home = fileSystem.Home();
        if (home.Failed()) {
            logger.Error("PathResolver", "Failed to resolve user home directory: " + home.Message());
            return std::nullopt;
        }

        const auto reposPath = home.Value() / "source" / "repos";
        const auto created = fileSystem.CreateDirectories(reposPath);
        if (created.Failed()) {
            logger.Error(
                "PathResolver",
                "Failed to create default source repository path " + reposPath.string() +
                    ": " + created.Message()
            );
            return std::nullopt;
        }

        const auto isDirectory = fileSystem.IsDirectory(reposPath);
        if (isDirectory.Failed() || !isDirectory.Value()) {
            logger.Error(
                "PathResolver",
                "Default source repository path is not a directory: " + reposPath.string() +
                    (isDirectory.Failed() ? ": " + isDirectory.Message() : "")
            );
            return std::nullopt;
        }

        return reposPath;
    }
}
