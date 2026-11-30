
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

#define MAX_LEXEME 100

// Check whether a word is a reserved keyword
int is_keyword(const char *word)
{
    int i;

    for(i = 0; i < sizeof(reserved_keywords) /
                    sizeof(reserved_keywords[0]); i++)
    {
        if(strcmp(word, reserved_keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Check whether an operator belongs to an array
int is_operator(const char *op, const char *arr[], int size)
{
    int i;

    for(i = 0; i < size; i++)
    {
        if(strcmp(op, arr[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Recognize identifiers and keywords
void read_word(FILE *fp, int ch)
{
    char word[MAX_LEXEME];
    int i = 0;

    word[i++] = ch;

    while((ch = fgetc(fp)) != EOF &&
          (isalnum((unsigned char)ch) || ch == '_'))
    {
        if(i < MAX_LEXEME - 1)
        {
            word[i++] = ch;
        }
    }

    word[i] = '\0';

    if(ch != EOF)
    {
        ungetc(ch, fp);
    }

    if(is_keyword(word))
    {
        printf("KEYWORD              : %s\n", word);
    }
    else
    {
        printf("IDENTIFIER           : %s\n", word);
    }
}

// Recognize integer and floating-point constants
void read_number(FILE *fp, int ch)
{
    char number[MAX_LEXEME];
    int i = 0;
    int is_float = 0;

    number[i++] = ch;

    while((ch = fgetc(fp)) != EOF &&
          isdigit((unsigned char)ch))
    {
        if(i < MAX_LEXEME - 1)
        {
            number[i++] = ch;
        }
    }

    // Check decimal point
    if(ch == '.')
    {
        is_float = 1;

        if(i < MAX_LEXEME - 1)
        {
            number[i++] = ch;
        }

        while((ch = fgetc(fp)) != EOF &&
              isdigit((unsigned char)ch))
        {
            if(i < MAX_LEXEME - 1)
            {
                number[i++] = ch;
            }
        }
    }

    // Check exponent: 1e5, 2.5E-3
    if(ch == 'e' || ch == 'E')
    {
        int exp_ch;
        int valid_exp = 0;

        number[i++] = ch;
        exp_ch = fgetc(fp);

        if(exp_ch == '+' || exp_ch == '-')
        {
            if(i < MAX_LEXEME - 1)
                number[i++] = exp_ch;

            exp_ch = fgetc(fp);
        }

        if(exp_ch != EOF && isdigit((unsigned char)exp_ch))
        {
            is_float = 1;
            valid_exp = 1;

            if(i < MAX_LEXEME - 1)
                number[i++] = exp_ch;

            while((exp_ch = fgetc(fp)) != EOF &&
                  isdigit((unsigned char)exp_ch))
            {
                if(i < MAX_LEXEME - 1)
                    number[i++] = exp_ch;
            }
        }

        if(valid_exp)
        {
            ch = exp_ch;
        }
        else
        {
            // Invalid exponent: restore the lookahead
            if(exp_ch != EOF)
                ungetc(exp_ch, fp);

            ch = 'e';
        }
    }

    number[i] = '\0';

    if(ch != EOF)
    {
        ungetc(ch, fp);
    }

    if(is_float)
    {
        printf("FLOAT_CONSTANT       : %s\n", number);
    }
    else
    {
        printf("INTEGER_CONSTANT     : %s\n", number);
    }
}

// Recognize string and character literals
void read_literal(FILE *fp, int delimiter)
{
    char literal[MAX_LEXEME];
    int ch;
    int i = 0;

    literal[i++] = delimiter;

    while((ch = fgetc(fp)) != EOF)
    {
        if(i < MAX_LEXEME - 2)
        {
            literal[i++] = ch;
        }

        if(ch == '\\')
        {
            ch = fgetc(fp);

            if(ch == EOF)
                break;

            if(i < MAX_LEXEME - 2)
                literal[i++] = ch;
        }
        else if(ch == delimiter)
        {
            break;
        }
    }

    literal[i] = '\0';

    if(delimiter == '"')
    {
        printf("STRING_LITERAL       : %s\n", literal);
    }
    else
    {
        printf("CHARACTER_CONSTANT   : %s\n", literal);
    }
}

// Recognize preprocessor directives and angle-bracket headers
void read_preprocessor(FILE *fp)
{
    char directive[MAX_LEXEME];
    int ch;
    int i = 0;

    directive[i++] = '#';

    while((ch = fgetc(fp)) != EOF &&
          isalpha((unsigned char)ch))
    {
        if(i < MAX_LEXEME - 1)
        {
            directive[i++] = ch;
        }
    }

    directive[i] = '\0';

    if(ch != EOF)
    {
        ungetc(ch, fp);
    }

    printf("PREPROCESSOR_DIRECTIVE: %s\n", directive);

    // If this is #include, check for a header name
    if(strcmp(directive, "#include") == 0)
    {
        do
        {
            ch = fgetc(fp);
        }
        while(ch != EOF && isspace((unsigned char)ch));

        if(ch == '<')
        {
            char header[MAX_LEXEME];
            int j = 0;

            header[j++] = '<';

            while((ch = fgetc(fp)) != EOF && ch != '>')
            {
                if(j < MAX_LEXEME - 2)
                {
                    header[j++] = ch;
                }
            }

            if(ch == '>')
            {
                header[j++] = '>';
            }

            header[j] = '\0';

            printf("HEADER_FILE          : %s\n", header);
        }
        else if(ch == '"')
        {
            char header[MAX_LEXEME];
            int j = 0;

            header[j++] = '"';

            while((ch = fgetc(fp)) != EOF && ch != '"')
            {
                if(j < MAX_LEXEME - 2)
                {
                    header[j++] = ch;
                }
            }

            if(ch == '"')
            {
                header[j++] = '"';
            }

            header[j] = '\0';

            printf("HEADER_FILE          : %s\n", header);
        }
        else if(ch != EOF)
        {
            ungetc(ch, fp);
        }
    }
}

// Recognize operators using longest-match lookahead
void read_operator(FILE *fp, int first)
{
    char op[4];
    int second;
    int third;
    int length = 1;

    op[0] = first;
    op[1] = '\0';

    second = fgetc(fp);

    if(second != EOF)
    {
        op[1] = second;
        op[2] = '\0';

        // Check three-character operators
        if(second == '<' || second == '>')
        {
            third = fgetc(fp);

            if(third == '=')
            {
                op[2] = third;
                op[3] = '\0';
                length = 3;
            }
            else if(third != EOF)
            {
                ungetc(third, fp);
            }
        }

        // Check two-character operators
        if(length == 1)
        {
            if(is_operator(op, assignment_operators,
                sizeof(assignment_operators) /
                sizeof(assignment_operators[0])) ||
               is_operator(op, relational_operators,
                sizeof(relational_operators) /
                sizeof(relational_operators[0])) ||
               is_operator(op, logical_operators,
                sizeof(logical_operators) /
                sizeof(logical_operators[0])) ||
               is_operator(op, bitwise_operators,
                sizeof(bitwise_operators) /
                sizeof(bitwise_operators[0])) ||
               is_operator(op, special_operators,
                sizeof(special_operators) /
                sizeof(special_operators[0])))
            {
                length = 2;
            }
            else
            {
                ungetc(second, fp);
                op[1] = '\0';
            }
        }
    }

    if(length == 3)
    {
        printf("OPERATOR             : %s\n", op);
    }
    else if(is_operator(op, assignment_operators,
              sizeof(assignment_operators) /
              sizeof(assignment_operators[0])))
    {
        printf("ASSIGNMENT_OPERATOR  : %s\n", op);
    }
    else if(is_operator(op, relational_operators,
              sizeof(relational_operators) /
              sizeof(relational_operators[0])))
    {
        printf("RELATIONAL_OPERATOR  : %s\n", op);
    }
    else if(is_operator(op, arithmetic_operators,
              sizeof(arithmetic_operators) /
              sizeof(arithmetic_operators[0])))
    {
        printf("ARITHMETIC_OPERATOR  : %s\n", op);
    }
    else if(is_operator(op, logical_operators,
              sizeof(logical_operators) /
              sizeof(logical_operators[0])))
    {
        printf("LOGICAL_OPERATOR     : %s\n", op);
    }
    else if(is_operator(op, bitwise_operators,
              sizeof(bitwise_operators) /
              sizeof(bitwise_operators[0])))
    {
        printf("BITWISE_OPERATOR     : %s\n", op);
    }
    else
    {
        printf("OPERATOR             : %s\n", op);
    }
}

// Recognize and skip comments
int handle_comment(FILE *fp)
{
    int ch = fgetc(fp);

    if(ch == '/')
    {
        while((ch = fgetc(fp)) != EOF && ch != '\n')
        {
            // Skip single-line comment
        }

        return 1;
    }

    if(ch == '*')
    {
        int previous = 0;

        while((ch = fgetc(fp)) != EOF)
        {
            if(previous == '*' && ch == '/')
                break;

            previous = ch;
        }

        return 1;
    }

    if(ch != EOF)
        ungetc(ch, fp);

    return 0;
}

int main(void)
{
    FILE *fptr;
    int ch;

    fptr = fopen("file1.txt", "r");

    if(fptr == NULL)
    {
        printf("Unable to open file1.txt\n");
        return 1;
    }

    printf("\n========== LEXICAL ANALYSIS ==========\n\n");

    while((ch = fgetc(fptr)) != EOF)
    {
        // Ignore whitespace
        if(isspace((unsigned char)ch))
        {
            continue;
        }

        // Preprocessor directives
        else if(ch == '#')
        {
            read_preprocessor(fptr);
        }

        // Identifiers and keywords
        else if(isalpha((unsigned char)ch) || ch == '_')
        {
            read_word(fptr, ch);
        }

        // Numeric constants
        else if(isdigit((unsigned char)ch))
        {
            read_number(fptr, ch);
        }

        // String literals
        else if(ch == '"')
        {
            read_literal(fptr, '"');
        }

        // Character constants
        else if(ch == '\'')
        {
            read_literal(fptr, '\'');
        }

        // Comments or division operator
        else if(ch == '/')
        {
            if(!handle_comment(fptr))
            {
                read_operator(fptr, ch);
            }
        }

        // Parentheses
        else if(ch == '(')
        {
            printf("OPEN_PARENTHESIS     : (\n");
        }
        else if(ch == ')')
        {
            printf("CLOSE_PARENTHESIS    : )\n");
        }

        // Curly braces
        else if(ch == '{')
        {
            printf("OPEN_BRACE           : {\n");
        }
        else if(ch == '}')
        {
            printf("CLOSE_BRACE          : }\n");
        }

        // Square brackets
        else if(ch == '[')
        {
            printf("OPEN_BRACKET         : [\n");
        }
        else if(ch == ']')
        {
            printf("CLOSE_BRACKET        : ]\n");
        }

        // Other special symbols
        else if(ch == ';')
        {
            printf("SEMICOLON            : ;\n");
        }
        else if(ch == ',')
        {
            printf("COMMA                : ,\n");
        }
        else if(ch == '.')
        {
            printf("DOT                  : .\n");
        }
        else if(ch == ':')
        {
            printf("COLON                : :\n");
        }
        else if(ch == '?')
        {
            printf("QUESTION_MARK        : ?\n");
        }

        // Operators
        else if(strchr("=+-*%<>!&|^~", ch) != NULL)
        {
            read_operator(fptr, ch);
        }

        // Unknown characters
        else
        {
            printf("UNKNOWN_TOKEN        : %c\n", ch);
        }
    }

    printf("\n========== ANALYSIS COMPLETE ==========\n");

    fclose(fptr);

    return 0;
}
