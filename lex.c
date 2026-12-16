/*
Design and implement a lexical analyzer using C language to recognize all valid tokens in
the input program. The lexical analyzer should ignore redundant spaces, tabs and
newlines. It should also ignore comments
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof", "static",
    "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
};

int num_keywords = 32;

int isKeyword(const char *str)
{
    for (int i = 0; i < num_keywords; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void lexicalAnalyzer(FILE *fp)
{
    int state = 0;
    char ch, next_ch;
    char buffer[MAX_LEN];
    int buf_idx = 0;

    while ((ch = fgetc(fp)) != EOF)
    {
        switch (state)
        {
            case 0:
                if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r')
                {
                    state = 0;
                }
                else if (isalpha(ch) || ch == '_')
                {
                    buffer[buf_idx++] = ch;
                    state = 1;
                }
                else if (isdigit(ch))
                {
                    buffer[buf_idx++] = ch;
                    state = 2;
                }
                else if (ch == '/')
                {
                    state = 3;
                }
                else if (ch == '=' || ch == '!' || ch == '<' || ch == '>')
                {
                    buffer[buf_idx++] = ch;
                    state = 6;
                }
                else if (strchr("+-*%&|^~", ch) != NULL)
                {
                    printf("<OPERATOR, %c>\n", ch);
                    state = 0;
                }
                else if (strchr(";,(){}[]", ch) != NULL)
                {
                    printf("<DELIMITER, %c>\n", ch);
                    state = 0;
                }
                else if (ch == '"')
                {
                    buffer[buf_idx++] = ch;
                    state = 7;
                }
                else
                {
                    printf("<UNKNOWN, %c>\n", ch);
                }
                break;

            case 1:
                if (isalnum(ch) || ch == '_')
                {
                    buffer[buf_idx++] = ch;
                }
                else
                {
                    buffer[buf_idx] = '\0';

                    if (isKeyword(buffer))
                    {
                        printf("<KEYWORD, %s>\n", buffer);
                    }
                    else
                    {
                        printf("<IDENTIFIER, %s>\n", buffer);
                    }

                    buf_idx = 0;
                    state = 0;
                    ungetc(ch, fp);
                }
                break;

            case 2:
                if (isdigit(ch) || ch == '.')
                {
                    buffer[buf_idx++] = ch;
                }
                else
                {
                    buffer[buf_idx] = '\0';
                    printf("<NUMBER, %s>\n", buffer);

                    buf_idx = 0;
                    state = 0;
                    ungetc(ch, fp);
                }
                break;

            case 3:
                if (ch == '/')
                {
                    state = 4;
                }
                else if (ch == '*')
                {
                    state = 5;
                }
                else
                {
                    printf("<OPERATOR, />\n");
                    state = 0;
                    ungetc(ch, fp);
                }
                break;

            case 4:
                if (ch == '\n')
                {
                    state = 0;
                }
                break;

            case 5:
                if (ch == '*')
                {
                    next_ch = fgetc(fp);

                    if (next_ch == '/')
                    {
                        state = 0;
                    }
                    else
                    {
                        ungetc(next_ch, fp);
                    }
                }
                break;

            case 6:
                if (ch == '=')
                {
                    buffer[buf_idx++] = ch;
                    buffer[buf_idx] = '\0';
                    printf("<OPERATOR, %s>\n", buffer);
                }
                else
                {
                    buffer[buf_idx] = '\0';
                    printf("<OPERATOR, %s>\n", buffer);
                    ungetc(ch, fp);
                }

                buf_idx = 0;
                state = 0;
                break;

            case 7:
                buffer[buf_idx++] = ch;

                if (ch == '"')
                {
                    buffer[buf_idx] = '\0';
                    printf("<STRING_LITERAL, %s>\n", buffer);

                    buf_idx = 0;
                    state = 0;
                }
                break;
        }
    }
}

int main()
{
    FILE *fp = fopen("input.c", "r");

    if (fp == NULL)
    {
        printf("Error: Could not open input.c\n");
        return 1;
    }

    printf("--- Lexical Analysis Output ---\n");

    lexicalAnalyzer(fp);

    fclose(fp);
    return 0;
}
