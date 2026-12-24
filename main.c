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

    FILE *access = fopen("access.log", "r");

    if (access == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    char linha[1024]; char ip[100]; char pagina[100];
    int status;
    int total = 0; int erros4xx = 0; int erros5xx = 0; int linha_invalida = 0;

    while(fgets(linha, sizeof(linha), access)) {
            //192.0.2.10 - - [24/Dec/2026:10:00:01 -0300] "GET /index.html HTTP/1.1" 200 2326
            if(sscanf(linha, "%100s %*s %*s %*[^]]] %*s %99s %*s %d %*d", ip, pagina, &status) == 3){
                total += 1;
                erros4xx += erro_4xx(status);
                erros5xx += erro_5xx(status);
                printf("%s %s\n", ip, pagina);
            } else {
                linha_invalida += 1;
            }
        }
    
    printf("Total = %d, 4xx = %d, 5xx = %d, linha invalida = %d\n", total, erros4xx, erros5xx, linha_invalida);

    fclose(access);

}