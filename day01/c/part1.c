#include <stdio.h>
#include <malloc.h>
#include <string.h>


int parseNumber(char * text, int n){
    int i = 0;

    int number = 0;
    while (i < n && text[i] != 0 && (text[i] >= '0' && text[i] <= '9'))
    {
        if (i ==0)
            number = text[i] - '0';
        else
            number = number * 10 + (text[i]- '0');

        i++;
    }

    return number;
}

int * readLinesAsNumbers(char * fileName,  int* length){
    FILE* file = fopen(fileName, "r");

    int i = 0;
    int resultSize = 10;
    int* result = malloc(resultSize * sizeof(int));

    char buffer[100];
    memset(buffer,0, sizeof(buffer));
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        int number = parseNumber(buffer,sizeof(buffer));
        result[i++] = number;
        memset(buffer,0, sizeof(buffer));

        if (i == resultSize){
            int newResultSize =  i + resultSize;
            int * newResult = malloc(newResultSize * sizeof(int));
            memcpy(newResult, result, resultSize * sizeof(int));
            free(result);
            result = newResult;
            resultSize = newResultSize;
        }

    }
    
    fclose(file);
    *length = i;
    return result;
}

int main(){
    int linesCount;
    int* lines = readLinesAsNumbers("input.txt",&linesCount);

    for (int i = 0; i < linesCount; i++)
    {
        printf("%d\n", lines[i]);
    }

    free(lines);
    return 0;
}