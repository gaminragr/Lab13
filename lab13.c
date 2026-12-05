#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_SYMBOLS 100
#define MAX_RESULT 500

int split_string(char text[], char symbols[][5]) 
{
    int i = 0;
    int count = 0;
    int length;
    unsigned char c;

    while (text[i] != '\0' && count < MAX_SYMBOLS) 
    {
        c = (unsigned char)text[i];

        if (c < 0x80) 
        {
            length = 1;
        } 
        else if ((c & 0xE0) == 0xC0) 
        {
            length = 2;
        } 
        else if ((c & 0xF0) == 0xE0) 
        {
            length = 3;
        } 
        else if ((c & 0xF8) == 0xF0) 
        {
            length = 4;
        } 
        else 
        {
            length = 1;
        }

        memcpy(symbols[count], text + i, length);
        symbols[count][length] = '\0';

        i += length;
        count++;
    }

    return count;
}

void upper_symbol(char source[], char result[]) 
{
    unsigned char first = (unsigned char)source[0];
    unsigned char second = (unsigned char)source[1];

    strcpy(result, source);

    if (first >= 'a' && first <= 'z') 
    {
        result[0] = first - 32;
    }
    else if (first == 0xD0 && second >= 0xB0 && second <= 0xBF) 
    {
        result[1] = second - 0x20;
    }
    else if (first == 0xD1 && second >= 0x80 && second <= 0x8F) 
    {
        result[0] = (char)0xD0;
        result[1] = second + 0x20;
    }
    else if (first == 0xD1 && second == 0x91) 
    {
        result[0] = (char)0xD0;
        result[1] = (char)0x81;
    }
}

void lower_symbol(char source[], char result[]) 
{
    unsigned char first = (unsigned char)source[0];
    unsigned char second = (unsigned char)source[1];

    strcpy(result, source);

    if (first >= 'A' && first <= 'Z') 
    {
        result[0] = first + 32;
    }
    else if (first == 0xD0 && second >= 0x90 && second <= 0x9F) 
    {
        result[1] = second + 0x20;
    }
    else if (first == 0xD0 && second >= 0xA0 && second <= 0xAF) 
    {
        result[0] = (char)0xD1;
        result[1] = second - 0x20;
    }
    else if (first == 0xD0 && second == 0x81) 
    {
        result[0] = (char)0xD1;
        result[1] = (char)0x91;
    }
}

int is_upper_symbol(char symbol[]) 
{
    unsigned char first = (unsigned char)symbol[0];
    unsigned char second = (unsigned char)symbol[1];

    if (first >= 'A' && first <= 'Z') 
    {
        return 1;
    }

    if (first == 0xD0 &&
        ((second >= 0x90 && second <= 0x9F) ||
         (second >= 0xA0 && second <= 0xAF) || second == 0x81)) 
    {
        return 1;
    }

    return 0;
}

int is_letter_a(char symbol[]) 
{
    if (strcmp(symbol, "a") == 0 || strcmp(symbol, "A") == 0 || strcmp(symbol, "а") == 0 || strcmp(symbol, "А") == 0) 
    {
        return 1;
    }

    return 0;
}

int count_symbols(char text[]) 
{
    int i;
    int count = 0;

    for (i = 0; text[i] != '\0'; i++) 
    {
        if (((unsigned char)text[i] & 0xC0) != 0x80) 
        {
            count++;
        }
    }

    return count;
}

int task1(char name[]) 
{
    char greeting[MAX_RESULT];
    char upperName[MAX_RESULT];
    char symbols[MAX_SYMBOLS][5];
    char temp[5];
    int n, i;

    strcpy(greeting, "Привет, ");
    strcat(greeting, name);

    printf("Обычное приветствие: ");
    puts(greeting);

    n = split_string(name, symbols);
    upperName[0] = '\0';

    for (i = 0; i < n; i++) 
    {
        upper_symbol(symbols[i], temp);
        strcat(upperName, temp);
    }

    printf("Имя заглавными буквами: %s\n", upperName);

    if (count_symbols(greeting) <= 40) 
    {
        while (count_symbols(greeting) < 40) 
        {
            strcat(greeting, "!");
        }

        printf("Приветствие длиной 40 символов: %s\n", greeting);
        printf("Количество символов: %d\n", count_symbols(greeting));
    } 
    else 
    {
        printf("Приветствие длиннее 40 символов, дополнить его до 40 нельзя.\n");
    }

    return 0;
}

int zadanie2(char name[]) 
{
    char symbols[MAX_SYMBOLS][5];
    char result[MAX_RESULT];
    char temp[5];
    int n, i, half;

    n = split_string(name, symbols);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        strcat(result, symbols[i]);
    }
    if (n > 0) 
    {
        strcat(result, symbols[n - 1]);
    }
    printf("1. Последняя буква удвоена: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        if (i == 0) 
        {
            lower_symbol(symbols[i], temp);
        } 
        else 
        {
            upper_symbol(symbols[i], temp);
        }
        strcat(result, temp);
    }
    printf("2. Первая строчная, остальные заглавные: %s\n", result);

    result[0] = '\0';
    if (n >= 2) 
    {
        strcat(result, symbols[1]);
        strcat(result, symbols[0]);
        for (i = 2; i < n; i++) 
        {
            strcat(result, symbols[i]);
        }
    } 
    else if (n == 1) 
    {
        strcat(result, symbols[0]);
    }
    printf("3. Первые две буквы поменялись местами: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n - 1; i++) 
    {
        strcat(result, symbols[i]);
    }
    if (n > 0) 
    {
        strcat(result, "_");
        strcat(result, symbols[n - 1]);
    }
    printf("4. Подчеркивание перед последней буквой: %s\n", result);

    result[0] = '\0';
    for (i = n - 1; i >= 0; i--) 
    {
        strcat(result, symbols[i]);
    }
    printf("5. Имя наоборот: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        if (i != 1) 
        {
            strcat(result, symbols[i]);
        }
    }
    printf("6. Вторая буква удалена: %s\n", result);

    result[0] = '\0';
    half = n / 2;
    for (i = 0; i < n; i++) 
    {
        if (i < half) 
        {
            lower_symbol(symbols[i], temp);
        } 
        else 
        {
            upper_symbol(symbols[i], temp);
        }
        strcat(result, temp);
    }
    printf("7. Первая половина строчная, вторая заглавная: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n && i < 3; i++) 
    {
        strcat(result, symbols[i]);
    }
    strcat(result, "...");
    printf("8. Первые три буквы и три точки: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        strcat(result, symbols[i]);
        strcat(result, " ");
    }
    printf("9. Пробел после каждой буквы: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        if (is_letter_a(symbols[i])) 
        {
            strcat(result, "@");
        } 
        else 
        {
            strcat(result, symbols[i]);
        }
    }
    printf("10. Буква а заменена на @: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        if (i == n - 2 && n >= 2) 
        {
            strcat(result, "-");
        } 
        else 
        {
            strcat(result, symbols[i]);
        }
    }
    printf("11. Предпоследняя буква заменена тире: %s\n", result);

    result[0] = '\0';
    for (i = 0; i < n; i++) 
    {
        if (is_upper_symbol(symbols[i])) 
        {
            strcat(result, symbols[i]);
            strcat(result, symbols[i]);
            strcat(result, symbols[i]);
            } 
            else 
            {
            strcat(result, symbols[i]);
        }
    }
    printf("12. Заглавная буква утроена: %s\n", result);

    return 0;
}

int main() 
{

    setlocale(LC_ALL, "RUS");

    task1(name); task2(name);
}
