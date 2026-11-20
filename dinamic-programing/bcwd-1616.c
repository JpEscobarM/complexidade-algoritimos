#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
#define MAX_PESSOAS 1000
#define MOD 1000000007LL

/*
        { 1                       p/n == 0 && p/k == 0 
        { 1                       p/n == 1  && p/k == 1
        { 0                       p/n > 0  && p/k == 0 
T(n,k)= { 0                       p/n == 0 && p/k > 0 
        { kT(n-1,k) + kT(n-1,k-1) p/n > 0 && k > 0 
*/

long long memo[MAX_PESSOAS+1][MAX_PESSOAS+1] = {0};


long long contar_formacoes(int quantidadeGarotos,int quantidadeGarotas){

    memo[0][0] = 1;
    memo[1][1] = 1;
    
    if(quantidadeGarotos == 0 && quantidadeGarotas == 0 ){
        return memo[quantidadeGarotos][quantidadeGarotas];
    }
    
    if(quantidadeGarotos > 0 && quantidadeGarotas == 0 ){
        return memo[quantidadeGarotos][quantidadeGarotas];
    }
    
    if(quantidadeGarotos == 0 && quantidadeGarotas > 0){
        return memo[quantidadeGarotos][quantidadeGarotas];
    }

    if(quantidadeGarotos == 1 && quantidadeGarotas ==1)
    {
        return memo[quantidadeGarotos][quantidadeGarotas];
    }

    
    for(int i = 1; i <= quantidadeGarotos; i ++){
        for(int j=1;  j <= quantidadeGarotas; j++ ){

           long long  garotoAtualComTodasKGarotas = j*memo[i-1][j];
           long long  garotoAtualComSomenteGarotaAtual = j*memo[i-1][j-1];
            
            memo[i][j] =(garotoAtualComTodasKGarotas + garotoAtualComSomenteGarotaAtual) % MOD;
        }
    }

    return memo[quantidadeGarotos][quantidadeGarotas];
}

//================================================
//                   Testes
//================================================

void teste_sem_garotos_e_sem_garotas(){

    assert(contar_formacoes(0,0) == 1);
}


void teste_com_alguns_garotos_e_nenhuma_garota(){

    assert(contar_formacoes(3,0) == 0);
}

void teste_com_nenhum_garoto_e_algumas_garotas(){

    assert(contar_formacoes(0,4) == 0);
}


void  teste_com_quatro_garotos_e_tres_garotas(){

    assert(contar_formacoes(4,3) == 36);

}

void teste_um_garoto_e_uma_garota(){

    assert(contar_formacoes(1,1) == 1);

}

void teste_sessenta_e_quatro_garotos_e_duas_garotas()
{
    assert(contar_formacoes(64, 2) == 582344006LL);
}

void executar_testes(){

    // caso base 1: p/n == 0 && p/k == 0 
    teste_sem_garotos_e_sem_garotas();

    // caso base 2: p/n == 1  && p/k == 1
    teste_um_garoto_e_uma_garota();

    // caso base 3: p/n > 0  && p/k == 0 
    teste_com_alguns_garotos_e_nenhuma_garota();

    // caso base 4: p/n == 0 && p/k > 0 
    teste_com_nenhum_garoto_e_algumas_garotas();

    // caso base 5: kT(n-1,k) + kT(n-1,k-1) p/n > 0 && k > 0
    teste_com_quatro_garotos_e_tres_garotas();

    // teste com entradas absurdas do beecrowd
    teste_sessenta_e_quatro_garotos_e_duas_garotas();

}

//================================================
//================================================


int main(){

   
    executar_testes();

    int b,g;

    while(1){

        scanf("%d %d",&b,&g);

        if(b == 0 && g == 0 ) break;

        printf("%lld\n",contar_formacoes(b,g));

    }

    return 0;
}