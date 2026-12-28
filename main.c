
#include <stdio.h>
#include "lexer.h"

int main()
{
    printf("Enter the filename to analyze: ");
    char filename[100];
    scanf("%s", filename);
    lexical_analyzer(filename);

    return 0;
}
