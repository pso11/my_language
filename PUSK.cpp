#include <stdio.h>
#include <cstdlib>

int main(const int argc, const char* argv[] )
{
    system(".\\front.bat");
    system(".\\middle.bat");
    system(".\\backend.bat");
    char cmd[1000] = {};
    snprintf(cmd, sizeof(cmd), ".\\Assembler.bat \"%s\" \"%s\" \"%s\"", argv[1], argv[2], argv[3]);
    system(cmd);
    snprintf(cmd, sizeof(cmd), ".\\VM.bat \"%s\"", argv[3]);
    system(cmd);
}
