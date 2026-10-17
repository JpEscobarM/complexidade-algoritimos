//no problema da mochila sem restricoes podemos ter varias unidades do mesmo item, sem um limite pré definido
//exemplo, a mochila tem capacidade 10kg e temos um objeto que pesa 2kg, logo podemos levar 5 desse objeto na mochila

//Mochila 0–1: leva ou não leva cada objeto, uma única vez.
//Mochila sem restrições: pode repetir cada tipo de objeto enquanto houver capacidade.

#include <stdio.h>
#include <stdlib.h>

#define PESOMAX 500

#define TIPOS_ITEM 45


int value[TIPOS_ITEM + 1] = {0, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 38, 63, 85, 89, 82};
int weight[TIPOS_ITEM + 1] = {0, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 38, 63, 85, 89, 82};


int memo[PESOMAX+1]; //cada posicao guarda o maior valor possivel, e o indice é o peso maximo antingido 



int  mochila(){


    for(int i = 1 ;  i <= PESOMAX; i++){

        int maiorValor = 0 ;

        for(int j = 1 ;  j < TIPOS_ITEM+1; j++ ){

            if(weight[j] <= i){

                int capacidadeRestante = i - weight[j];

                int valorComItem = value[j] + memo[capacidadeRestante];

                if(valorComItem > maiorValor) { 
                    maiorValor = valorComItem;
                }
           
            }

        }

        memo[i] = maiorValor;

    }

return memo[PESOMAX];

}

int main(){


    int maiorValor = mochila();

    printf("\n O maior valor encontrado foi %d\n ",maiorValor);

return 0;
}
