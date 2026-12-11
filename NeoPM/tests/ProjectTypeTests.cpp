#include <NeoPM/Contracts/IProjectType.h>
#include <NeoPM/Core/Project/CMakeListsBuilder.h>

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>

namespace {
    class TemporaryProjectDirectory {
    public:
        TemporaryProjectDirectory() {
            const auto suffix = std::chrono::steady_clock::now().time_since_epoch().count();
            m_path = std::filesystem::temp_directory_path() /
                ("NeoPM.ProjectTypeTests." + std::to_string(suffix));
            std::filesystem::create_directories(m_path);
        }

        ~TemporaryProjectDirectory() {
            std::error_code error;
            std::filesystem::remove_all(m_path, error);
        }

        const std::filesystem::path& Path() const noexcept {
            return m_path;
        }

    private:
        std::filesystem::path m_path;
    };

    NeoPM::Contracts::ProjectGenerationContext MakeContext(
        const std::filesystem::path& projectRoot
    ) {
        NeoPM::Contracts::ProjectGenerationContext context;
        context.projectName = "SampleApp";
        context.projectRoot = projectRoot;
        return context;
    }
}

TEST(ProjectTypeTests, CreatesValidCMakeListsProject) {
    TemporaryProjectDirectory directory;
    NeoPM::Core::Project::CMakeListsBuilder builder("SampleApp");
    NeoPM::Contracts::IProjectType& projectType = builder;

    builder
        .AddCompileFile("App.xaml.cpp")
        .AddCompileFile("MainWindow.xaml.cpp")
        .AddGeneratedXamlSources()
        .AddHeaderFile("include\\SampleApp\\Main.h")
        .AddResourceAssetGlob()
        .AddResourceSyncModule("cmake/NeoWPFResources.cmake");

    const auto context = MakeContext(directory.Path());
    ASSERT_EQ(projectType.Name(), std::string("cmakelists"));
    ASSERT_TRUE(projectType.Generate(context));

    const auto cmakeFile = directory.Path() / "CMakeLists.txt";
    const auto presetsFile = directory.Path() / "CMakePresets.json";
    ASSERT_TRUE(std::filesystem::is_regular_file(cmakeFile));
    ASSERT_TRUE(std::filesystem::is_regular_file(presetsFile));

    std::ifstream cmakeInput(cmakeFile);
    const std::string cmakeContent{
        std::istreambuf_iterator<char>(cmakeInput),
        std::istreambuf_iterator<char>()};
    EXPECT_NE(cmakeContent.find("project(\"SampleApp\" LANGUAGES CXX)"), std::string::npos);
    EXPECT_NE(cmakeContent.find("App.xaml.cpp"), std::string::npos);
    EXPECT_NE(cmakeContent.find("MainWindow.xaml.cpp"), std::string::npos);
    EXPECT_NE(cmakeContent.find("GENERATED_XAML_SOURCES"), std::string::npos);
    EXPECT_NE(cmakeContent.find("RESOURCE_ASSETS"), std::string::npos);
    EXPECT_NE(cmakeContent.find("neowpf_sync_resources(SampleApp)"), std::string::npos);
}

TEST(ProjectTypeTests, NewCommandUsesExtendedUmbrellaOnlyInGeneratedSources) {
    const auto generatorPath = std::filesystem::path(NEOPM_SOURCE_DIR) /
        "src" / "Core" / "Commands" / "New" / "NewCommand.Generators.cpp";
    std::ifstream generatorInput(generatorPath);
    ASSERT_TRUE(generatorInput.is_open());

    const std::string generator{
        std::istreambuf_iterator<char>(generatorInput),
        std::istreambuf_iterator<char>()};
    const auto mainWindowStart = generator.find("bool NewCommand::GenerateMainWindow(");
    const auto appStart = generator.find("bool NewCommand::GenerateApp(", mainWindowStart);
    const auto assemblyStart = generator.find("bool NewCommand::GenerateAssemblyInfo(", appStart);
    ASSERT_NE(mainWindowStart, std::string::npos);
    ASSERT_NE(appStart, std::string::npos);
    ASSERT_NE(assemblyStart, std::string::npos);

    const std::string_view mainWindowTemplate{
        generator.data() + mainWindowStart,
        appStart - mainWindowStart};
    const std::string_view appTemplate{
        generator.data() + appStart,
        assemblyStart - appStart};

    const auto checkTemplate = [](std::string_view code,
                                  std::string_view sourceContentMarker,
                                  std::string_view nextContentMarker) {
        const auto headerStart = code.find("auto headerContent =");
        const auto sourceStart = code.find(sourceContentMarker, headerStart);
        const auto nextContentStart = code.find(nextContentMarker, sourceStart);
        EXPECT_NE(headerStart, std::string_view::npos);
        EXPECT_NE(sourceStart, std::string_view::npos);
        EXPECT_NE(nextContentStart, std::string_view::npos);
        if (headerStart == std::string_view::npos ||
            sourceStart == std::string_view::npos ||
            nextContentStart == std::string_view::npos) {
            return;
        }

        const auto headerTemplate = code.substr(headerStart, sourceStart - headerStart);
        const auto sourceTemplate = code.substr(sourceStart, nextContentStart - sourceStart);
        EXPECT_NE(headerTemplate.find("NeoWPF/NeoWPF.h"), std::string_view::npos);
        EXPECT_EQ(headerTemplate.find("NeoWPF/NeoWPFx.h"), std::string_view::npos);
        EXPECT_NE(sourceTemplate.find("NeoWPF/NeoWPFx.h"), std::string_view::npos);
        EXPECT_NE(sourceTemplate.find("Replace with NeoWPF.h to opt out"), std::string_view::npos);
    };

    checkTemplate(mainWindowTemplate, "auto sourceContent =", "auto xamlContent =");
    checkTemplate(appTemplate, "auto appContent =", "auto xamlContent =");
    EXPECT_NE(mainWindowTemplate.find("class MainWindow : public Window"), std::string_view::npos);
    EXPECT_NE(appTemplate.find("int Entry(const LaunchContext& launch)"), std::string_view::npos);
    EXPECT_NE(appTemplate.find("namespace NeoWPF::Core {"), std::string_view::npos);
}

TEST(ProjectTypeTests, MapsPlatformPresetsToTheirPinnedSdkInstallations) {
    TemporaryProjectDirectory directory;
    NeoPM::Core::Project::CMakeListsBuilder builder("SampleApp");
    const auto windowsRoot = directory.Path() / "SDK" / "Windows-x64" / "1.4.0";
    const auto linuxRoot = directory.Path() / "SDK" / "Linux-x64" / "1.3.2";
    std::map<std::string, NeoPM::Contracts::SdkPlatformConfiguration> sdkPlatforms{
        {"Windows", {
            "1.4.0",
            {windowsRoot / "include", windowsRoot / "third_party" / "include"},
            windowsRoot / "Debug" / "NeoWPF.Windows.Debug.lib",
            windowsRoot / "Release" / "NeoWPF.Windows.Release.lib",
            windowsRoot / "Entry" / "NeoWPF.Windows.Entry.obj"}},
        {"Linux", {
            "1.3.2",
            {linuxRoot / "include", linuxRoot / "third_party" / "include"},
            linuxRoot / "Debug" / "libNeoWPF.Linux.Debug.a",
            linuxRoot / "Release" / "libNeoWPF.Linux.Release.a",
            linuxRoot / "Entry" / "NeoWPF.Linux.Entry.o"}}};
    auto context = MakeContext(directory.Path());
    context.defaultConfiguration = "release";
    context.sdkPlatforms = sdkPlatforms;
    builder.SetSdkPlatforms(sdkPlatforms);

    ASSERT_TRUE(builder.Generate(context));

    std::ifstream cmakeInput(directory.Path() / "CMakeLists.txt");
    const std::string cmakeContent{
        std::istreambuf_iterator<char>(cmakeInput),
        std::istreambuf_iterator<char>()};
    std::ifstream presetsInput(directory.Path() / "CMakePresets.json");
    const nlohmann::json presets = nlohmann::json::parse(std::string{
        std::istreambuf_iterator<char>(presetsInput),
        std::istreambuf_iterator<char>()});

    EXPECT_NE(cmakeContent.find("NEOWPF_INCLUDE_DIRECTORIES"), std::string::npos);
    EXPECT_NE(cmakeContent.find("Windows-x64/1.4.0/third_party/include"), std::string::npos);
    EXPECT_NE(cmakeContent.find("Linux-x64/1.3.2/third_party/include"), std::string::npos);
    EXPECT_NE(cmakeContent.find("Windows-x64/1.4.0/Debug/NeoWPF.Windows.Debug.lib"), std::string::npos);
    EXPECT_NE(cmakeContent.find("Linux-x64/1.3.2/Release/libNeoWPF.Linux.Release.a"), std::string::npos);
    EXPECT_NE(cmakeContent.find("target_sources(SampleApp PRIVATE \"${NEOWPF_ENTRY_OBJECT}\")"), std::string::npos);
    EXPECT_NE(cmakeContent.find("NEOWPF_ENTRY_OBJECT"), std::string::npos);
    const auto findPreset = [&presets](const std::string& name) {
        return std::find_if(presets["configurePresets"].begin(), presets["configurePresets"].end(),
            [&name](const auto& preset) { return preset["name"] == name; });
    };
    const auto windowsPreset = findPreset("windows-base");
    const auto linuxPreset = findPreset("linux-base");
    ASSERT_NE(windowsPreset, presets["configurePresets"].end());
    ASSERT_NE(linuxPreset, presets["configurePresets"].end());
    EXPECT_EQ((*windowsPreset)["cacheVariables"]["NEOWPF_SDK_VERSION"], "1.4.0");
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_SDK_VERSION"], "1.3.2");
    EXPECT_EQ((*windowsPreset)["cacheVariables"]["NEOWPF_LIBRARY_DEBUG"],
        (windowsRoot / "Debug" / "NeoWPF.Windows.Debug.lib").generic_string());
    EXPECT_EQ((*windowsPreset)["cacheVariables"]["NEOWPF_LIBRARY_RELEASE"],
        (windowsRoot / "Release" / "NeoWPF.Windows.Release.lib").generic_string());
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_LIBRARY_DEBUG"],
        (linuxRoot / "Debug" / "libNeoWPF.Linux.Debug.a").generic_string());
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_LIBRARY_RELEASE"],
        (linuxRoot / "Release" / "libNeoWPF.Linux.Release.a").generic_string());
    EXPECT_EQ((*windowsPreset)["cacheVariables"]["NEOWPF_ENTRY_OBJECT"],
        (windowsRoot / "Entry" / "NeoWPF.Windows.Entry.obj").generic_string());
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_ENTRY_OBJECT"],
        (linuxRoot / "Entry" / "NeoWPF.Linux.Entry.o").generic_string());
    EXPECT_EQ(cmakeContent.find("NEOWPF_ROOT"), std::string::npos);
}

TEST(ProjectTypeTests, LeavesMissingPlatformSdkPathsUnset) {
    TemporaryProjectDirectory directory;
    NeoPM::Core::Project::CMakeListsBuilder builder("SampleApp");
    const auto windowsRoot = directory.Path() / "SDK" / "Windows-x64" / "1.4.0";
    const std::map<std::string, NeoPM::Contracts::SdkPlatformConfiguration> sdkPlatforms{
        {"Windows", {
            "1.4.0",
            {windowsRoot / "include"},
            windowsRoot / "Debug" / "NeoWPF.Windows.Debug.lib",
            windowsRoot / "Release" / "NeoWPF.Windows.Release.lib",
            windowsRoot / "Entry" / "NeoWPF.Windows.Entry.obj"}}};
    auto context = MakeContext(directory.Path());
    context.sdkPlatforms = sdkPlatforms;
    builder.SetSdkPlatforms(sdkPlatforms);

    ASSERT_TRUE(builder.Generate(context));

    std::ifstream cmakeInput(directory.Path() / "CMakeLists.txt");
    const std::string cmakeContent{
        std::istreambuf_iterator<char>(cmakeInput),
        std::istreambuf_iterator<char>()};
    EXPECT_NE(cmakeContent.find("NEOWPF_LIBRARY_DEBUG, NEOWPF_LIBRARY_RELEASE, and"), std::string::npos);
    EXPECT_NE(cmakeContent.find("before building for ${CMAKE_SYSTEM_NAME}"), std::string::npos);

    std::ifstream presetsInput(directory.Path() / "CMakePresets.json");
    const nlohmann::json presets = nlohmann::json::parse(std::string{
        std::istreambuf_iterator<char>(presetsInput),
        std::istreambuf_iterator<char>()});
    const auto linuxPreset = std::find_if(
        presets["configurePresets"].begin(),
        presets["configurePresets"].end(),
        [](const auto& preset) { return preset["name"] == "linux-base"; });
    ASSERT_NE(linuxPreset, presets["configurePresets"].end());
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_INCLUDE_DIRECTORIES"], "");
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_LIBRARY_DEBUG"], "");
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_LIBRARY_RELEASE"], "");
    EXPECT_EQ((*linuxPreset)["cacheVariables"]["NEOWPF_ENTRY_OBJECT"], "");
}
