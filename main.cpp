#include <iostream>
#include <filesystem>

int main(int argc, char **argv)
{
    for (int i = 0; i < argc; ++i)
    {
        char *arg = *(argv + i);

        std::cout << arg << std::endl;
    }

    return 0;
}