#include <stdio.h>

int main(){
    int a[10], i, j, t;
    printf("请输入10个整数：\n");
    for(i=0; i<10;i++){
        scanf("%d",&a[i]);
    }
    for(i=0; i<10;i++){
        for(j=i+1;j<10;j++){
            if(a[i]>a[j]){
                t=a[i];
                a[i]=a[j];
                a[j]=t;
            }
        }
    }
    printf("排序后的数组为：\n");
    for(i=0; i<10; i++){
        printf("%d ", a[i]);
    }
    return 0;
}