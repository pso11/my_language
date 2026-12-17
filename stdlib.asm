

:базовая_стоимость
SQRT
POP AX
RET

:показать_оценки
OUT
RET

:жеребьёвка
IN
POP AX
RET

:показать_правила
OUTG
RET

:поплакать_в_кис_энд_край
POP CX
POP DX
PUSH DX
POP [CX + 0]
RET
