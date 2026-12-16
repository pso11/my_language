#include <stdio.h>
#include <cstdlib>

int main(const int argc, const char* argv[] )
{
    system(".\\frontend_part\\front.bat");
    system(".\\middle_end\\middle.bat");
    system(".\\backend_part\\backend.bat");

    char asm_full[_MAX_PATH] = {};
    char txt_full[_MAX_PATH] = {};
    char bin_full[_MAX_PATH] = {};
    _fullpath(asm_full, argv[1], _MAX_PATH);
    _fullpath(txt_full, argv[2], _MAX_PATH);
    _fullpath(bin_full, argv[3], _MAX_PATH);

    char cmd[1500] = {};
    snprintf(cmd, sizeof(cmd), "..\\Assembler\\Assembler\\Assembler.bat \"%s\" \"%s\" \"%s\"", asm_full, txt_full, bin_full);
    system(cmd);

    snprintf(cmd, sizeof(cmd), "..\\Assembler\\VM\\VM.bat \"%s\"", bin_full);
    system(cmd);

    return 0;
}
