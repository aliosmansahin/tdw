#include <iostream>
#include <filesystem>
#include <vector>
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
                std::cout << " ";

            if (r == recursion - 1)
            {
                /* Current tab */
                if (isEnd)
                {
                    if (isFolder)
                        std::cout << toFolderEnd;
                    else
                        std::cout << toFileEnd;
                }
                else
                {
                    if (isFolder)
                        std::cout << toFolder;
                    else
                        std::cout << toFile;
                }
            }
            else if (prevIsEnd[r]) // If one of previous is end of its directory, print space
                std::cout << " ";
            else
                std::cout << lineVertical;

            /* Horizontal lines to the file */
            for (int i = 0; i < tabCount; ++i)
            {
                if (r == recursion - 1)
                {
                    if (isFolder)
                        std::cout << lineHorizontalFolder;
                    else
                        std::cout << lineHorizontalFile;
                }
                else
                    std::cout << " ";
            }
        }

        std::cout << " " << filename << std::endl;

        if (isFolder)
        {
            prevIsEnd.push_back(isEnd);
            HandleRecursiveTree(path, prevIsEnd);
            prevIsEnd.pop_back();
        }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* Getting console directory that the app runs */
    std::filesystem::path startPath = std::filesystem::current_path();

    // Current file
    std::cout << startPath.filename().string() << std::endl;

    // Handle directories of currents file recursively
    HandleRecursiveTree(startPath);

    return 0;
}