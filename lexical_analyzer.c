#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN 100

/* List of C keywords */
const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue",
    "default", "do", "double", "else", "enum", "extern",
    "float", "for", "goto", "if", "int", "long",
    "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};

int keywordCount = 32;

/* Check whether a word is a keyword */
int isKeyword(char *word)
{
    int i;

    for (i = 0; i < keywordCount; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

/* Check whether character is a separator */
int isSeparator(char ch)
{
    return (ch == ';' || ch == ',' || ch == '(' ||
            ch == ')' || ch == '{' || ch == '}' ||
            ch == '[' || ch == ']');
}

/* Check whether character starts an operator */
int isOperator(char ch)
{
    return (ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == '%' || ch == '=' ||
            ch == '<' || ch == '>' || ch == '!' ||
            ch == '&' || ch == '|' || ch == '^');
}

/* Check whether character is a special symbol */
int isSpecialSymbol(char ch)
{
    return (ch == '#' || ch == ':' || ch == '?' ||
            ch == '~');
}

int main()
{
    FILE *fp;
    char ch;
    char token[MAX_TOKEN];

    int i;

    int keywordsCount = 0;
    int identifiersCount = 0;
    int operatorsCount = 0;
    int constantsCount = 0;
    int stringLiteralsCount = 0;
    int separatorsCount = 0;
    int specialSymbolsCount = 0;
    int commentsCount = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL)
    {
        printf("Error: Cannot open input.txt\n");
        return 1;
    }

    printf("TOKEN\t\tTYPE\n");
    printf("----------------------------------------\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        /* Ignore white spaces */
        if (isspace(ch))
        {
            continue;
        }

        /* Handle comments */
        if (ch == '/')
        {
            char next = fgetc(fp);

            /* Single-line comment */
            if (next == '/')
            {
                commentsCount++;

                while ((ch = fgetc(fp)) != '\n' && ch != EOF)
                {
                    /* Skip comment */
                }

                continue;
            }

            /* Multi-line comment */
            else if (next == '*')
            {
                commentsCount++;

                char prev = '\0';

                while ((ch = fgetc(fp)) != EOF)
                {
                    if (prev == '*' && ch == '/')
                        break;

                    prev = ch;
                }

                continue;
            }

            /* Division operator */
            else
            {
                ungetc(next, fp);

                printf("/\t\tOperator\n");
                operatorsCount++;

                continue;
            }
        }

        /* Handle identifiers and keywords */
        if (isalpha(ch) || ch == '_')
        {
            i = 0;

            token[i++] = ch;

            while ((ch = fgetc(fp)) != EOF &&
                   (isalnum(ch) || ch == '_'))
            {
                if (i < MAX_TOKEN - 1)
                    token[i++] = ch;
            }

            token[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fp);

            if (isKeyword(token))
            {
                printf("%s\t\tKeyword\n", token);
                keywordsCount++;
            }
            else
            {
                printf("%s\t\tIdentifier\n", token);
                identifiersCount++;
            }

            continue;
        }

        /* Handle numeric constants */
        if (isdigit(ch))
        {
            i = 0;

            token[i++] = ch;

            while ((ch = fgetc(fp)) != EOF &&
                   (isdigit(ch) || ch == '.'))
            {
                if (i < MAX_TOKEN - 1)
                    token[i++] = ch;
            }

            token[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fp);

            printf("%s\t\tConstant\n", token);
            constantsCount++;

            continue;
        }

        /* Handle string literals */
        if (ch == '"')
        {
            i = 0;

            token[i++] = ch;

            while ((ch = fgetc(fp)) != EOF)
            {
                if (i < MAX_TOKEN - 1)
                    token[i++] = ch;

                if (ch == '"')
                    break;
            }

            token[i] = '\0';

            printf("%s\t\tString Literal\n", token);
            stringLiteralsCount++;

            continue;
        }

        /* Handle character constants */
        if (ch == '\'')
        {
            i = 0;

            token[i++] = ch;

            while ((ch = fgetc(fp)) != EOF)
            {
                if (i < MAX_TOKEN - 1)
                    token[i++] = ch;

                if (ch == '\'')
                    break;
            }

            token[i] = '\0';

            printf("%s\t\tConstant\n", token);
            constantsCount++;

            continue;
        }

        /* Handle separators */
        if (isSeparator(ch))
        {
            printf("%c\t\tSeparator\n", ch);
            separatorsCount++;

            continue;
        }

        /* Handle special symbols */
        if (isSpecialSymbol(ch))
        {
            printf("%c\t\tSpecial Symbol\n", ch);
            specialSymbolsCount++;

            continue;
        }

        /* Handle operators */
        if (isOperator(ch))
        {
            char next;
            char op[3];

            next = fgetc(fp);

            /* Two-character operators */
            if ((ch == '=' && next == '=') ||
                (ch == '!' && next == '=') ||
                (ch == '<' && next == '=') ||
                (ch == '>' && next == '=') ||
                (ch == '+' && next == '+') ||
                (ch == '-' && next == '-') ||
                (ch == '&' && next == '&') ||
                (ch == '|' && next == '|') ||
                (ch == '+' && next == '=') ||
                (ch == '-' && next == '=') ||
                (ch == '*' && next == '=') ||
                (ch == '%' && next == '='))
            {
                op[0] = ch;
                op[1] = next;
                op[2] = '\0';

                printf("%s\t\tOperator\n", op);
                operatorsCount++;
            }
            else
            {
                if (next != EOF)
                    ungetc(next, fp);

                printf("%c\t\tOperator\n", ch);
                operatorsCount++;
            }

            continue;
        }
    }

    fclose(fp);

    printf("\n========================================\n");
    printf("Token Count\n");
    printf("========================================\n");

    printf("Keywords        : %d\n", keywordsCount);
    printf("Identifiers     : %d\n", identifiersCount);
    printf("Operators       : %d\n", operatorsCount);
    printf("Constants       : %d\n", constantsCount);
    printf("String Literals : %d\n", stringLiteralsCount);
    printf("Separators      : %d\n", separatorsCount);
    printf("Special Symbols : %d\n", specialSymbolsCount);
    printf("Comments        : %d\n", commentsCount);

    return 0;
}