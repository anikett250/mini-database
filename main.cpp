#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

void REPL(std::filesystem::path directory);
void Data(std::filesystem::path directory,
          const std::string &command,
          const std::string &argument,
          std::string &selectedFile,
          std::string arg1,
          std::string arg2,
          std::string arg3);
void createDB(std::filesystem::path directory, std::string argument);
void deleteDB(std::filesystem::path directory, std::string argument);
void showfiles(std::filesystem::path directory, std::string argument);
void Createtable(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3);
void Showtable(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile);
void Trunc(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile);
void Update(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3);
void Trunc2(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3);

int main()
{
    std::filesystem::path directory = "./files";
    if (!exists(directory))
    {
        std::filesystem::create_directory(directory);
    }
    REPL(directory);
}

void REPL(std::filesystem::path directory)
{
    std::string input;
    std::string selectedFile;
    while (input != ".exit")
    {
        std::cout << "db > ";
        std::getline(std::cin, input);

        if (input == ".exit")
        {
            return;
        }
        std::stringstream ss(input);

        std::string command;
        std::string arg1;
        std::string arg2;
        std::string arg3;
        std::string argument;

        ss >> command >> argument >> arg1 >> arg2 >> arg3;
        if (command == "create")
        {
            createDB(directory, argument);
        }
        if (command == "delete")
        {
            deleteDB(directory, argument);
        }
        if (command == "show")
        {
            showfiles(directory, argument);
        }
        if (command == "select" || command == "add")
        {
            Data(directory, command, argument, selectedFile, arg1, arg2, arg3);
        }
        if (command == "table")
        {
            Createtable(directory, command, argument, selectedFile, arg1, arg2, arg3);
        }
        if (command == "show_table")
        {
            Showtable(directory, command, argument, selectedFile);
        }
        if (command == "truncate")
        {
            Trunc(directory, command, argument, selectedFile);
        }
        if (command == "update")
        {
            Update(directory, command, argument, selectedFile, arg1, arg2, arg3);
        }
        if (command == "remove")
        {
            Trunc2(directory, command, argument, selectedFile, arg1, arg2, arg3);
        }
    }
}

void Data(std::filesystem::path directory,
          const std::string &command,
          const std::string &argument,
          std::string &selectedFile,
          std::string arg1,
          std::string arg2,
          std::string arg3)
{
    if (command == "select")
    {
        selectedFile = argument;

        if (std::filesystem::exists(directory / selectedFile))
        {
            std::cout << "Selected: " << selectedFile << '\n';
        }
        else
        {
            std::cout << "Database not found.\n";
        }
    }
    else if (command == "add")
    {
        if (selectedFile.empty())
        {
            std::cout << "No File selected.\n";
            return;
        }

        if (std::filesystem::file_size(directory / selectedFile) == 0)
        {
            std::cout << "Create a Table \n";
        }
        std::ofstream file(directory / selectedFile, std::ios::app);

        if (std::filesystem::file_size(directory / selectedFile) != 0)
        {
            file << argument << " | " << arg1 << " | " << arg2 << " | " << arg3 << '\n';
        }
    }
}

void createDB(std::filesystem::path directory, std::string argument)
{
    if (argument.size() < 4 || argument.substr(argument.size() - 4) != ".db")
    {
        argument += ".db";
    }

    std::ofstream file(directory / argument);
    if (file)
    {
        std::cout << "File Created \n";
    }
    else
    {
        std::cerr << "Error Creating the File \n";
    }
}

void deleteDB(std::filesystem::path directory, std::string argument)
{
    std::filesystem::remove(directory / argument);
}

void showfiles(std::filesystem::path directory, std::string argument)
{
    for (const auto &entry : std::filesystem::directory_iterator(directory))
    {
        std::cout << entry.path().filename() << '\n';
    }
}

void Createtable(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3)
{
    std::ofstream file(directory / selectedFile, std::ios::app);
    file << argument << " | " << arg1 << " | " << arg2 << " | " << arg3 << '\n';
}

void Showtable(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile)
{
    std::ifstream file(directory / selectedFile);

    std::string line;

    while (std::getline(file, line))
    {
        std::cout << line << '\n';
    }
}

void Trunc(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile)
{
    std::ofstream fileout(directory / selectedFile, std::ios::trunc);
    std::cout << "Successfully Truncated \n";
}

void Update(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3)
{

    std::ofstream file(directory / "temp.db");
    std::fstream filein(directory / selectedFile);
    std::string s;
    while (std::getline(filein, s))
    {
        std::string line;

        std::stringstream ss(s);

        std::string id;
        ss >> id;
        if (id == argument)
        {
            file << argument << " | " << arg1 << " | " << arg2 << " | " << arg3 << '\n';
        }
        else
        {
            file << s << '\n';
        }
    }
    filein.close();
    file.close();
    std::filesystem::remove(directory / selectedFile);
    std::filesystem::rename(directory / "temp.db", directory / selectedFile);
}

void Trunc2(std::filesystem::path directory, const std::string &command, const std::string &argument, std::string &selectedFile, std::string arg1, std::string arg2, std::string arg3)
{
    std::ofstream file(directory / "temp.db");
    std::fstream filein(directory / selectedFile);
    std::string s;
    while (std::getline(filein, s))
    {
        std::stringstream ss(s);

        std::string id;
        ss >> id;
        if (id == argument)
        {
            continue;
        }

        file << s << '\n';
    }
    filein.close();
    file.close();
    std::filesystem::remove(directory / selectedFile);
    std::filesystem::rename(directory / "temp.db", directory / selectedFile);
}