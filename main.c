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

int procurar_iguais (char lista[][100], int quantidade , char item[]){
    for (int i = 0; i < quantidade; i++){
        if (strcmp(lista[i], item) == 0){
            return i;
        }
    }
    return -1;
}

void ordenar(char lista[][100], int vezes[], int quantidade){

    for (int i = 0; i < quantidade - 1; i++){
        for (int j = 0; j < quantidade - 1 - i; j++){
            if (vezes[j] < vezes[j + 1]){
                char temp[100];
                strcpy(temp, lista[j]);
                strcpy(lista[j], lista[j + 1]);
                strcpy(lista[j + 1], temp);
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

    char ips[100][100]; char ip[100];
    char paginas[100][100]; char pagina[100];
    int vezes_ip[100]; int vezes_pagina[100];
    int quant_ips = 0; int posicao_ip; int quant_paginas = 0; int posicao_pagina;
    char linha[1024];
    int status;
    int total = 0; int erros4xx = 0; int erros5xx = 0; int linha_invalida = 0;

    while(fgets(linha, sizeof(linha), access)) {
            //192.0.2.10 - - [24/Dec/2026:10:00:01 -0300] "GET /index.html?ref=menu HTTP/1.1" 200 2326
            if(sscanf(linha, "%99s %*s %*s %*[^]]] %*s %99s %*s %d %*d", ip, pagina, &status) == 3){

                for (int i = 0; pagina[i] != '\0'; i++){
                    if (pagina[i] == '?'){
                        pagina[i] = '\0';
                    }
                }

                posicao_ip = procurar_iguais(ips, quant_ips, ip);
                if (posicao_ip == -1){
                    if (quant_ips < 100){
                        strcpy(ips[quant_ips], ip);
                        vezes_ip[quant_ips] = 1;
                        quant_ips++;
                    }
                }
                else{
                    vezes_ip[posicao_ip]++;
                }

                posicao_pagina = procurar_iguais(paginas, quant_paginas, pagina);
                if (posicao_pagina == -1){
                    if (quant_paginas < 100){
                        strcpy(paginas[quant_paginas], pagina);
                        vezes_pagina[quant_paginas] = 1;
                        quant_paginas++;
                    }
                }
                else{
                    vezes_pagina[posicao_pagina]++;
                }
                
                total += 1;
                erros4xx += erro_4xx(status);
                erros5xx += erro_5xx(status);
            } else {
                linha_invalida += 1;
            }
        }
    
    ordenar(ips, vezes_ip, quant_ips);
    ordenar(paginas, vezes_pagina, quant_paginas);

    for (int i = 0; i < quant_ips && i < 10; i++){
        printf("%s %d\n", ips[i], vezes_ip[i]);
    }
    
    printf("\n");

    for (int i = 0; i < quant_paginas && i < 10; i++){
        printf("%s %d\n", paginas[i], vezes_pagina[i]);
    }
    
    printf("\n");
    
    printf("Total = %d, 4xx = %d, 5xx = %d, linha invalida = %d\n", total, erros4xx, erros5xx, linha_invalida);

    fclose(access);

}