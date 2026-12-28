#include <stdio.h>
#include <string.h>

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

int ip_igual (char ips[][30], int quantidade , char ip[]){
    for (int i = 0; i < quantidade; i++){
        if (strcmp(ips[i], ip) == 0){
            return i;
        }
    }
    return -1;
}

void ordenar(char ips[][30], int vezes[], int quantidade){

    for (int i = 0; i < quantidade - 1; i++){
        for (int j = 0; j < quantidade - 1 - i; j++){
            if (vezes[j] < vezes[j + 1]){
                char ip_temp[30];
                strcpy(ip_temp, ips[j]);
                strcpy(ips[j], ips[j + 1]);
                strcpy(ips[j + 1], ip_temp);
                int quant_temp = vezes[j];
                vezes[j] = vezes[j + 1];
                vezes[j + 1] = quant_temp;
            }
        }
    }

}

int main(void) {

    FILE *access = fopen("access.log", "r");

    if (access == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    char ips[100][30]; char ip[30];
    int vezes[100];
    int quant_ips = 0; int posicao;
    char linha[1024]; char pagina[100];
    int status;
    int total = 0; int erros4xx = 0; int erros5xx = 0; int linha_invalida = 0;

    while(fgets(linha, sizeof(linha), access)) {
            //192.0.2.10 - - [24/Dec/2026:10:00:01 -0300] "GET /index.html HTTP/1.1" 200 2326
            if(sscanf(linha, "%29s %*s %*s %*[^]]] %*s %99s %*s %d %*d", ip, pagina, &status) == 3){
                posicao = ip_igual(ips, quant_ips, ip);
                if (posicao == -1){
                    if (quant_ips < 100){
                        strcpy(ips[quant_ips], ip);
                        vezes[quant_ips] = 1;
                        quant_ips++;
                    }
                }
                else{
                    vezes[posicao]++;
                }
                
                total += 1;
                erros4xx += erro_4xx(status);
                erros5xx += erro_5xx(status);
            } else {
                linha_invalida += 1;
            }
        }
    
    ordenar(ips, vezes, quant_ips);

    for (int i = 0; i < quant_ips && i < 10; i++){
        printf("%s %d\n", ips[i], vezes[i]);
    }
    
    printf("Total = %d, 4xx = %d, 5xx = %d, linha invalida = %d\n", total, erros4xx, erros5xx, linha_invalida);

    fclose(access);

}