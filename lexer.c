
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"

const char *keywords[] = {
    "int", "float", "char", "double",
    "if", "else", "while", "for",
    "return", "void", "break", "continue",
    "switch", "case", "default", "do",
    "long", "short", "unsigned", "signed",
    "const", "static", "struct"
};

int is_keyword(char *word)
{
    int count = sizeof(keywords) / sizeof(keywords[0]);

    for(int i = 0; i < count; i++)
    {
        if(strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

void lexical_analyzer(const char *filename)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }

    char ch;
    char buffer[100];
    int i;
    int line = 1;
    int errors = 0;

    printf("\n========== LEXICAL ANALYSIS ==========\n");
    printf("%-20s %-20s %s\n", "TOKEN", "LEXEME", "LINE");
    printf("------------------------------------------------\n");

    while((ch = fgetc(fp)) != EOF)
    {
        if(ch == '\n')
        {
            line++;
            continue;
        }

        if(isspace(ch))
            continue;

        // Identifier or keyword
        if(isalpha(ch) || ch == '_')
        {
            i = 0;
            buffer[i++] = ch;

            while((ch = fgetc(fp)) != EOF &&
                  (isalnum(ch) || ch == '_'))
            {
                if(i < 99)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';

            if(ch != EOF)
                ungetc(ch, fp);

            if(is_keyword(buffer))
                printf("%-20s %-20s %d\n",
                       "KEYWORD", buffer, line);
            else
                printf("%-20s %-20s %d\n",
                       "IDENTIFIER", buffer, line);
        }

        // Number
        else if(isdigit(ch))
        {
            i = 0;
            buffer[i++] = ch;

            int invalid = 0;
            int dot_count = 0;

            while((ch = fgetc(fp)) != EOF &&
                  (isalnum(ch) || ch == '.' || ch == '_'))
            {
                if(ch == '.')
                    dot_count++;

                if(isalpha(ch) || ch == '_' || dot_count > 1)
                    invalid = 1;

                if(i < 99)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';

            if(ch != EOF)
                ungetc(ch, fp);

            if(invalid)
            {
                printf("LEXICAL ERROR       %-20s %d\n",
                       buffer, line);
                errors++;
            }
            else
            {
                printf("%-20s %-20s %d\n",
                       "NUMBER", buffer, line);
            }
        }

        // Operators
        else if(strchr("+-*/%=<>!&|^~", ch))
        {
            printf("%-20s %-20c %d\n",
                   "OPERATOR", ch, line);
        }

        // Special symbols
        else if(strchr(";,(){}[]", ch))
        {
            printf("%-20s %-20c %d\n",
                   "SPECIAL SYMBOL", ch, line);
        }

        // String literal
        else if(ch == '"')
        {
            i = 0;
            int closed = 0;

            buffer[i++] = ch;

            while((ch = fgetc(fp)) != EOF)
            {
                if(ch == '\n')
                    line++;

                if(i < 99)
                    buffer[i++] = ch;

                if(ch == '\\')
                {
                    int next = fgetc(fp);

                    if(next == EOF)
                        break;

                    if(next == '\n')
                        line++;

                    if(i < 99)
                        buffer[i++] = next;

                    continue;
                }

                if(ch == '"')
                {
                    closed = 1;
                    break;
                }

                if(ch == '\n')
                    break;
            }

            buffer[i] = '\0';

            if(closed)
            {
                printf("%-20s %-20s %d\n",
                       "STRING", buffer, line);
            }
            else
            {
                printf("LEXICAL ERROR       Unterminated string at line %d\n",
                       line);
                errors++;
            }
        }

        // Invalid character
        else
        {
            printf("LEXICAL ERROR       Invalid character '%c' at line %d\n",
                   ch, line);
            errors++;
        }
    }

    printf("------------------------------------------------\n");
    printf("Total lexical errors: %d\n", errors);

    fclose(fp);
}
