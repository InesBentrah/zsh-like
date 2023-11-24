#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aux.h"

int transformerStringEnInt(char* a){
    int result = 0;
    for(int i=0; i<strlen(a); i++){
        result = result * 10 + (a[i]-'0');
    }
    return result;
}