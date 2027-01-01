#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <utility>

namespace {

using CmdFunc = std::function<int(int, char**)>;

std::map<std::string, CmdFunc> commands;

void AddCmd(std::string name, CmdFunc function)
{
    const auto [command, inserted] = commands.emplace(std::move(name), std::move(function));

    if (!inserted)
    {
        std::cerr << "Command already registered: " << command->first
                  << ". Old command was kept\n";
    }
}

int Help(int, char**)
{
    std::cout << "Usage: neopm <command> [arguments]\n\n"
                 "Available commands:\n";

    for (const auto& command : commands)
    {
        std::cout << "  " << command.first << '\n';
    }

    return 0;
}

}

int main(int argc, char** argv)
{
    AddCmd("help", Help);

    if (argc < 2)
    {
        return Help(0, nullptr);
    }

    const auto command = commands.find(argv[1]);
    if (command == commands.end())
    {
        std::cerr << "Unknown command: " << argv[1] << '\n';
        return 2;
    }

    return command->second(argc - 2, argv + 2);
}
