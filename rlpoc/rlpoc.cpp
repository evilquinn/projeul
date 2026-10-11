

#include <iostream>

#include <readline/history.h>
#include <readline/readline.h>

int main()
{
    std::cout << "hello cpp" << std::endl;
    for (size_t i = 0; i < 10; ++i)
    {
        char* line = readline("");
        if (!line) 
            return 0;
        if (strlen(line) != 0)
        {
            add_history(line);
        }
        free(line);
    }
    return 0;
}
