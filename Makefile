GCC = gcc

MODULO = modulo
PROGRAMAS = labRendiTobar

labRendiTobar:
	$(GCC) $(MODULO).c -c
	$(GCC) $@.c $(MODULO).o -o $@
clear:
	$(RM) $(PROGRAMAS) $(MODULO).o
