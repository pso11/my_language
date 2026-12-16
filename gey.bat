.\frontend_part\front.exe %1 .\frontend_part\tree.txt
.\middle_end\middleend.exe .\frontend_part\tree.txt .\middle_end\tree.txt
.\backend_part\backend.exe .\middle_end\tree.txt .\assembler.asm .\stdlib.asm
..\Assembler\Assembler\Assembler.exe .\assembler.asm ..\Assembler\assembler.txt ..\Assembler\assembler.bin
..\Assembler\VM\VM.exe ..\Assembler\assembler.bin
