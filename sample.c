#include <stdio.h>
#include <string.h>
#include "sandbox.h"

int main() {
    SandBox mainbox = newSandBox();

    int *p = sballoc(mainbox, int, 3);
    char *name = sballoc(mainbox, char, 25);
    
    p[0] = 1; p[1] = 2; p[2] = 4;
    strcpy(name, "John Doe");
    printf("p: %d, %d, %d\n", p[0], p[1], p[2]);
    puts(name);
    
    freebox(mainbox);
    return 0;
}