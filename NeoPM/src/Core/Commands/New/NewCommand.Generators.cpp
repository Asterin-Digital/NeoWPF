#include <NeoPM/Core/Commands/NewCommand.h>
#include <NeoPM/Core/Project/CMakeListsBuilder.h>
#include <NeoPM/Core/ToolchainBootstrap.h>
#include <NeoPM/Sdk/SdkManager.h>
#include <NeoPM/Utils/Guid.h>
#include <NeoPM/Utils/Logger.h>

#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace NeoPM::Core::Commands {

constexpr const char* kGeneratedApacheLicense =
    "/*\n"
    "Apache 2.0 License — Copyright (c) 2026 Asterin Digital\n"
    "See LICENSE file in the NeoPM project directory for full license text.\n"
    "*/\n\n";

    bool NewCommand::GenerateMainWindow(
        const std::filesystem::path& projectRoot
    ) {
        auto headerPath = projectRoot / "include" / m_projectName / "MainWindow.xaml.h";
        auto xamlPath = projectRoot / "MainWindow.xaml";
        auto sourcePath = projectRoot / "MainWindow.xaml.cpp";

        auto headerContent =
            std::string(kGeneratedApacheLicense) +
            "#pragma once\n\n"
            "#include <NeoWPF/NeoWPF.h>\n"
            "\n"
            "namespace " + m_projectName + " {\n"
            "    using namespace NeoWPF;\n"
            "    class MainWindow : public Window {\n"
            "    public:\n"
            "        MainWindow();\n"
            "        void InitializeComponent();\n"
            "    };\n"
            "}\n";

        auto sourceContent =
            std::string(kGeneratedApacheLicense) +
            "#include <NeoWPF/NeoWPFx.h> // Replace with NeoWPF.h to opt out of extended global names.\n"
            "#include <" + m_projectName + "/MainWindow.xaml.h>\n\n"
            "namespace " + m_projectName + " {\n"
            "    MainWindow::MainWindow()\n"
            "    {\n"
            "        InitializeComponent();\n"
            "    }\n"
            "}\n";

        auto xamlContent =
            "<Window x:Class=\"" + m_projectName + ".MainWindow\" Title=\"" + m_projectName + "\">\n"
            "    <Window.Content>\n"
            "        <Grid />\n"
            "    </Window.Content>\n"
            "</Window>\n";

        auto headerFile = std::ofstream(headerPath);
        if (!headerFile) {
            return false;
        }
        headerFile << headerContent;
        headerFile.close();

        auto sourceFile = std::ofstream(sourcePath);
        if (!sourceFile) {
            return false;
        }
        sourceFile << sourceContent;
        sourceFile.close();

        auto xamlFile = std::ofstream(xamlPath);
        if (!xamlFile) {
            return false;
        }
        xamlFile << xamlContent;
        xamlFile.close();

        return true;
    }

    bool NewCommand::GenerateApp(
        const std::filesystem::path& projectRoot
    ) {
        auto headerPath = projectRoot / "include" / m_projectName / "App.xaml.h";
        auto xamlPath = projectRoot / "App.xaml";
        auto appPath = projectRoot / "App.xaml.cpp";

        auto headerContent =
            std::string(kGeneratedApacheLicense) +
            "#pragma once\n\n"
            "#include <NeoWPF/NeoWPF.h>\n\n"
            "namespace " + m_projectName + " {\n"
            "    using namespace NeoWPF;\n"
            "    class App : public Application {\n"
            "    public:\n"
            "        App();\n"
            "        void InitializeComponent();\n"
            "    };\n"
            "}\n";

        auto appContent =
            std::string(kGeneratedApacheLicense) +
            "#include <NeoWPF/NeoWPFx.h> // Replace with NeoWPF.h to opt out of extended global names.\n"
            "#include <" + m_projectName + "/Xaml.h>\n"
            "#include <" + m_projectName + "/AssemblyInfo.h>\n"
            "#include <" + m_projectName + "/Generated/Resources.generated.h>\n"
            "\n\n"
            "namespace " + m_projectName + " {\n"
            "    App::App()\n"
            "    {\n"
            "        InitializeComponent();\n"
            "    }\n"
            "}\n\n"
            "namespace NeoWPF::Core {\n"
            "int Entry(const LaunchContext& launch) {\n"
            "    auto app = New<" + m_projectName + "::App>();\n"
            "    Application::SetCurrent(app);\n"
            "    Application::Initialize();\n"
            "    auto& runtimeApp = Application::Current();\n\n"
            "    const auto& executableDirectory = launch.ExecutableDirectory();\n"
            "    if (executableDirectory.Fail()) {\n"
            "        Dev::Catastrophic(\n"
            "            \"Failed to resolve the application executable directory: %s\",\n"
            "            executableDirectory.Error().c_str());\n"
            "        return 1;\n"
            "    }\n\n"
            "    // Register resource providers\n"
            "    if (!executableDirectory.Value().empty()) {\n"
            "        runtimeApp.Resources().RegisterProvider(\n"
            "            std::make_unique<ExternalFileResourceProvider>(\n"
            "                executableDirectory.Value()));\n"
            "    }\n"
            "    ::" + m_projectName + "::Resources::RegisterAll();\n\n"
            "    auto mainWindow = New<" + m_projectName + "::MainWindow>();\n"
            "    auto window = runtimeApp.CreateWindow(mainWindow, 900, 680);\n\n"
            "    return Application::Run();\n"
            "}\n"
            "}\n";

        auto xamlContent =
            "<Application x:Class=\"" + m_projectName + ".App\" />\n";

        auto appFile = std::ofstream(appPath);
        if (!appFile) {
            return false;
        }
        appFile << appContent;
        appFile.close();

        auto headerFile = std::ofstream(headerPath);
        if (!headerFile) {
            return false;
        }
        headerFile << headerContent;
        headerFile.close();

        auto xamlFile = std::ofstream(xamlPath);
        if (!xamlFile) {
            return false;
        }
        xamlFile << xamlContent;
        xamlFile.close();

        return true;
    }

    bool NewCommand::GenerateAssemblyInfo(
        const std::filesystem::path& projectRoot
    ) {
        const auto uuid = NeoPM::Utils::GenerateGuid();
        auto headerPath = projectRoot / "include" / m_projectName / "AssemblyInfo.h";
        auto sourcePath = projectRoot / "AssemblyInfo.cpp";

        auto headerContent =
            std::string(kGeneratedApacheLicense) +
            "#pragma once\n\n"
            "namespace " + m_projectName + " {\n"
            "    namespace AssemblyInfo {\n"
            "        extern const wchar_t* Name;\n"
            "        extern const char* Uuid;\n"
            "        extern const char* Version;\n"
            "        extern const char* Company;\n"
            "        extern const char* Description;\n"
            "    }\n"
            "}\n";

        auto sourceContent =
            std::string(kGeneratedApacheLicense) +
            "#include <" + m_projectName + "/AssemblyInfo.h>\n\n"
            "namespace " + m_projectName + " {\n"
            "    namespace AssemblyInfo {\n"
            "        const wchar_t* Name = L\"" + m_projectName + "\";\n"
            "        const char* Uuid = \"" + uuid + "\";\n"
            "        const char* Version = \"1.0.0\";\n"
            "        const char* Company = \"\";\n"
            "        const char* Description = \"\";\n"
            "    }\n"
            "}\n";

        auto headerFile = std::ofstream(headerPath);
        if (!headerFile) {
            return false;
        }
        headerFile << headerContent;
        headerFile.close();

        auto sourceFile = std::ofstream(sourcePath);
        if (!sourceFile) {
            return false;
        }
        sourceFile << sourceContent;
        sourceFile.close();

        return true;
    }

    bool NewCommand::GenerateProjectFiles(
        const std::filesystem::path& projectRoot
    ) {
        auto& logger = Utils::Logger::Instance();

        std::map<std::string, NeoPM::Contracts::SdkPlatformConfiguration> sdkPlatforms;

        if (m_sdkSource == "user") {
            const auto findLibrary = [](const std::filesystem::path& directory) {
                for (const auto& entry : std::filesystem::directory_iterator(directory)) {
                    if (entry.is_regular_file() &&
                        (entry.path().extension() == ".lib" || entry.path().extension() == ".a")) {
                        return entry.path();
                    }
                }
                return std::filesystem::path{};
            };
            NeoPM::Contracts::SdkPlatformConfiguration configuration;
            configuration.version = "user";
            for (const auto& includeDirectory : m_sdkIncludeDirectories) {
                configuration.includeDirectories.emplace_back(includeDirectory);
            }
            const auto libraryRoot = std::filesystem::path(*m_sdkLibraryPath);
            configuration.debugLibraryPath = findLibrary(libraryRoot / "Debug");
            configuration.releaseLibraryPath = findLibrary(libraryRoot / "Release");
            configuration.entryObjectPath = std::filesystem::path(*m_sdkEntryObjectPath);
            sdkPlatforms.emplace(NEOPM_SDK_PLATFORM, std::move(configuration));
            logger.Info("NewCommand", "Using user SDK (" + m_sdkConfiguration + ")");
        }
        else {
            SdkManager sdkManager;
            logger.Info("NewCommand", "Checking production NeoWPF SDK availability...");
            if (!sdkManager.RefreshSdks()) {
                logger.Error("NewCommand", "No complete SDK is available for the current platform");
                return false;
            }
            const std::string platform = NEOPM_SDK_PLATFORM;
            const std::string architecture = NEOPM_SDK_ARCHITECTURE;
            const auto installation = sdkManager.GetSdkInstallation(platform, architecture);
            if (!installation) {
                logger.Error(
                    "NewCommand",
                    "No pinned SDK is installed for " + platform + "-" + architecture);
                return false;
            }
            sdkPlatforms.emplace(platform, NeoPM::Contracts::SdkPlatformConfiguration{
                installation->version,
                installation->includeDirectories,
                installation->debugLibraryPath,
                installation->releaseLibraryPath,
                installation->entryObjectPath});
        }

        for (const auto* platform : {"Windows", "Linux"}) {
            if (sdkPlatforms.find(platform) == sdkPlatforms.end()) {
                logger.Warning(
                    "NewCommand",
                    "NeoWPF SDK paths for " + std::string(platform) +
                        " were left unset. Configure NEOWPF_INCLUDE_DIRECTORIES, "
                        "NEOWPF_LIBRARY_DEBUG, NEOWPF_LIBRARY_RELEASE, and "
                        "NEOWPF_ENTRY_OBJECT in that platform's configure preset "
                        "before building for " + platform + ".");
            }
        }

        auto cmakeModuleDir = projectRoot / "cmake";
        std::filesystem::create_directories(cmakeModuleDir);

        const auto localCMakeModulePath = cmakeModuleDir / "NeoWPFResources.cmake";
        auto localModule = std::ofstream(localCMakeModulePath, std::ios::out | std::ios::trunc);
        if (!localModule) {
            logger.Error("NewCommand", "Failed to create project-local CMake resource sync module");
            return false;
        }
        localModule << ToolchainBootstrap::BuildResourceSyncCMakeModule(ToolchainBootstrap::GetToolExecutablePath());
        localModule.close();

        Project::CMakeListsBuilder cmakeBuilder(m_projectName);
        cmakeBuilder
            .AddCompileFile("App.xaml.cpp")
            .AddCompileFile("MainWindow.xaml.cpp")
            .AddGeneratedXamlSources()
            .AddCompileFile("AssemblyInfo.cpp")
            .AddCompileFile("Generated/Resources.generated.cpp")
            .AddHeaderFile("include/" + m_projectName + "/MainWindow.xaml.h")
            .AddHeaderFile("include/" + m_projectName + "/App.xaml.h")
            .AddHeaderFile("include/" + m_projectName + "/Xaml.h")
            .AddHeaderFile("include/" + m_projectName + "/AssemblyInfo.h")
            .AddHeaderFile("include/" + m_projectName + "/Generated/Resources.generated.h")
            .AddResourceAssetGlob()
            .AddResourceSyncModule("cmake/NeoWPFResources.cmake");

        cmakeBuilder.SetSdkPlatforms(sdkPlatforms);

        NeoPM::Contracts::ProjectGenerationContext context{
            m_projectName,
            projectRoot,
            m_sdkConfiguration,
            sdkPlatforms
        };

        if (!cmakeBuilder.Generate(context)) {
            logger.Error("NewCommand", "Failed to generate CMake project files");
            return false;
        }

        logger.Info("NewCommand", "Generated CMake project files");
        return true;
    }

    bool NewCommand::GenerateResourceManifest(
        const std::filesystem::path& projectRoot
    ) {
        auto manifestPath = projectRoot / "Resources" / "resources.json";

        auto content =
            "{\n"
            "  \"resources\": [],\n"
            "  \"xaml\": [\n"
            "    {\"key\": \"App\", \"path\": \"App.xaml\"},\n"
            "    {\"key\": \"MainWindow\", \"path\": \"MainWindow.xaml\"}\n"
            "  ]\n"
            "}\n";

        auto file = std::ofstream(manifestPath);
        if (!file) {
            return false;
        }

        file << content;
        file.close();

        return true;
    }

    bool NewCommand::GenerateResourceStubs(
        const std::filesystem::path& projectRoot
    ) {
        auto& logger = Utils::Logger::Instance();

        auto headerDir = projectRoot / "include" / m_projectName / "Generated";
        auto headerPath = headerDir / "Resources.generated.h";
        auto sourcePath = projectRoot / "Generated" / "Resources.generated.cpp";

        auto headerContent =
            std::string(kGeneratedApacheLicense) +
            "#pragma once\n\n"
            "#include <NeoWPF/NeoWPF.h>\n\n"
            "namespace " + m_projectName + "::Resources {\n"
            "    // Resource keys for this project\n"
            "    // Generated by NeoPM sync-resources command\n\n"
            "    // Register all resources with the ResourceManager\n"
            "    void RegisterAll();\n"
            "}\n";

        auto sourceContent =
            std::string(kGeneratedApacheLicense) +
            "#include <" + m_projectName + "/Generated/Resources.generated.h>\n\n"
            "namespace " + m_projectName + "::Resources {\n"
            "    void RegisterAll() {\n"
            "        // Resources will be registered here by sync-resources command\n"
            "    }\n"
            "}\n";

        std::filesystem::create_directories(headerDir);
        std::filesystem::create_directories(sourcePath.parent_path());

        auto headerFile = std::ofstream(headerPath, std::ios::out | std::ios::trunc);
        if (!headerFile) {
            logger.Error("NewCommand", "Failed to create Resources.generated.h");
            return false;
        }
        headerFile << headerContent;
        headerFile.close();

        auto sourceFile = std::ofstream(sourcePath, std::ios::out | std::ios::trunc);
        if (!sourceFile) {
            logger.Error("NewCommand", "Failed to create Resources.generated.cpp");
            return false;
        }
        sourceFile << sourceContent;
        sourceFile.close();

        return true;
    }

}
