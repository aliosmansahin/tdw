#include <iostream>
#include <filesystem>
#include <vector>
#include <unordered_map>
#include <functional>
#include <fstream>
#ifdef _WIN32
#include <windows.h>
#endif

/* Characters for tree */
const char *lineVertical = "\u2502";         // │ (179)
const char *toFile = "\u251C";               // ├ (195)
const char *toFolder = "\u255E";             // ╞ (198)
const char *lineHorizontalFile = "\u2500";   // ─ (196)
const char *lineHorizontalFolder = "\u2550"; // ═ (205)
const char *toFileEnd = "\u2514";            // └ (192)
const char *toFolderEnd = "\u2558";          // ╘ (212)

int tabCount = 5; // Spaces between two tabs

struct Option
{
    bool hasArg;
    std::function<void(char *)> handle;
};

std::unordered_map<std::string_view, Option> opts;

std::ostream *out = &std::cout; // filestream or iostream

bool exportFile = false;

/*

tree-directory-viewer
|---- helper
|
|
|

*/

void HandleRecursiveTree(std::filesystem::path currentPath, std::vector<bool> prevIsEnd = {})
{
    auto iter = std::filesystem::directory_iterator(currentPath);
    auto end = std::filesystem::directory_iterator();

    int recursion = static_cast<int>(prevIsEnd.size()) + 1; // Current recursion count

    while (iter != end)
    {
        auto item = *iter;

        /* End check */
        iter++;
        bool isEnd = (iter == end);

        std::filesystem::path path = item.path();

        const std::string &filename = path.filename().string();
        bool isFolder = std::filesystem::is_directory(item.path());

        /* Print previous tab lines of tree */
        for (int r = 0; r < recursion; ++r)
        {
            if (r != 0)
                *out << " ";

            if (r == recursion - 1)
            {
                /* Current tab */
                if (isEnd)
                {
                    if (isFolder)
                        *out << toFolderEnd;
                    else
                        *out << toFileEnd;
                }
                else
                {
                    if (isFolder)
                        *out << toFolder;
                    else
                        *out << toFile;
                }
            }
            else if (prevIsEnd[r]) // If one of previous is end of its directory, print space
                *out << " ";
            else
                *out << lineVertical;

            /* Horizontal lines to the file */
            for (int i = 0; i < tabCount; ++i)
            {
                if (r == recursion - 1)
                {
                    if (isFolder)
                        *out << lineHorizontalFolder;
                    else
                        *out << lineHorizontalFile;
                }
                else
                    *out << " ";
            }
        }

        *out << " " << filename << std::endl;

        if (isFolder)
        {
            prevIsEnd.push_back(isEnd);
            HandleRecursiveTree(path, prevIsEnd);
            prevIsEnd.pop_back();
        }
    }
}

void InitArgs()
{
    opts.insert({"--export-tree", Option{true, [](char *arg)
                                         {
                                             out = new std::ofstream(arg);
                                             exportFile = true;
                                         }}});
}

int main(int argc, char **argv)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    InitArgs(); // Initialize options and their handler functions

    /* Check for the options */
    for (int i = 0; i < argc; ++i)
    {
        auto iter = opts.find(*(argv + i));

        if (iter == opts.end())
            continue;

        if (iter->second.hasArg)
        {
            i++;
            if (i == argc)
            {
                std::cout << "invalid combine of args" << std::endl;
                return -1;
            }

            char *arg = *(argv + i);

            if (opts.count(arg) > 0)
            {
                std::cout << "invalid combine of args" << std::endl;
                return -1;
            }

            iter->second.handle(arg);
        }
        else
            iter->second.handle(nullptr);
    }

    /* Getting console directory that the app runs */
    std::filesystem::path startPath = std::filesystem::current_path();

    // Current file
    *out << startPath.filename().string() << std::endl;

    // Handle directories of currents file recursively
    HandleRecursiveTree(startPath);

    if (exportFile)
    {
        std::cout << "exported" << std::endl;
        delete out;
    }

    return 0;
}