#include <stdio.h>
#include <stdbool.h>

typedef int ElemType;

typedef struct{
    ElemType data[100];
    int length;
} SqList;

void DeleteElem(SqList *L, ElemType x){
    int k = 0;
    for(i = 0; i < L->Length; i++){
        if(L->data[i] != x){
            L->data[k++] = L->data[i];
        }
    }
    L->length = k;
}

int main(){
    Sqlist L;
    int n;
    ElemType x;

    if(scanf("%d", &n) != 1 || n < 1 || n > 100){
        printf("Error\n");
        return 0;
    }
    L.length = n;

    
}