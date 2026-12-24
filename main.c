#include <stdio.h>

int erro_4xx(int erro) {

        if (erro >= 400 && erro < 500){
            return 1;
        }
        return 0;
    }

int erro_5xx (int erro){

    if (erro >= 500 && erro < 600){
        return 1;
    }
    return 0;
}

int main(void) {

    int status;
    int total = 0; int erros4xx = 0; int erros5xx = 0;

    printf("Digite os erros: ");

    while(scanf("%d", &status) == 1 && status != 0) {
        total += 1;
        erros4xx += erro_4xx(status);
        erros5xx += erro_5xx(status);
    }

    printf("Total = %d, 4xx = %d, 5xx = %d", total, erros4xx, erros5xx);

    return 0;
}