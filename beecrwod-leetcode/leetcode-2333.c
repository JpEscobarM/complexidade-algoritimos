
#include <stdio.h>
#include <stdlib.h>

#define OPEN_POSITION -2783163
#define PAI(i) (((i)-1)/2)
#define FILHO_ESQUERDA(i) ((i)*(2)+1)
#define FILHO_DIREITA(i) ((i)*(2)+2)

long long *heap;
int heapSizeIndex;
int *paiHeap;


// CRIAR HEAP
long long *createHeap(int numSize){

    heap = malloc(sizeof(long long) * numSize);
    paiHeap = malloc(sizeof(int) * numSize);

    for(int i = 0; i < numSize; i++){
        heap[i] = OPEN_POSITION;
    }

    return heap;
}


// CORRIGIR HEAP ASCENDENTE
void correctingWhileAscending(int index){

    if(index != 0 && heap[index] > heap[PAI(index)]){

        long long temp = heap[PAI(index)];
        heap[PAI(index)] = heap[index];
        heap[index] = temp;

        int tempPai = paiHeap[PAI(index)];
        paiHeap[PAI(index)] = paiHeap[index];
        paiHeap[index] = tempPai;

        correctingWhileAscending(PAI(index));
    }
}


// CORRIGIR HEAP DESCENDENTE
void correctingWhileDescending(int index){

    if(FILHO_ESQUERDA(index) < heapSizeIndex){

        int indexFilho = FILHO_ESQUERDA(index);

        if(FILHO_DIREITA(index) < heapSizeIndex &&
           heap[FILHO_DIREITA(index)] > heap[indexFilho]){

            indexFilho = FILHO_DIREITA(index);
        }

        if(heap[index] > heap[indexFilho]){
            return;
        }
        else{

            long long temp = heap[index];
            heap[index] = heap[indexFilho];
            heap[indexFilho] = temp;

            int tempPai = paiHeap[index];
            paiHeap[index] = paiHeap[indexFilho];
            paiHeap[indexFilho] = tempPai;

            correctingWhileDescending(indexFilho);
        }
    }
}


// INSERIR VALOR NO HEAP
void insertValueOnHeap(long long v, int i){

    paiHeap[heapSizeIndex] = i;
    heap[heapSizeIndex] = v;

    correctingWhileAscending(heapSizeIndex);

    heapSizeIndex++;
}


// REMOVER MAIOR VALOR
long long getMaxValue(){

    long long maxValue = heap[0];

    heap[0] = heap[heapSizeIndex - 1];
    paiHeap[0] = paiHeap[heapSizeIndex - 1];

    heapSizeIndex--;

    correctingWhileDescending(0);

    return maxValue;
}


// CONSTRUIR HEAP
int heapify(int *nums1, int *nums2, int numSize){

    long long diference;

    for(int i = 0; i < numSize; i++){

        diference = (long long) nums1[i] - nums2[i];

        if(diference < 0){
            diference = -diference;
        }

        insertValueOnHeap(diference, i);
    }

    return 0;
}


// FUNCAO DO LEETCODE
long long minSumSquareDiff(
    int* nums1,
    int nums1Size,
    int* nums2,
    int nums2Size,
    int k1,
    int k2
){

    heapSizeIndex = 0;

    long long lastDiff = OPEN_POSITION;

    createHeap(nums2Size);

    heapify(nums1, nums2, nums1Size);

    while((k1 > 0 || k2 > 0) && lastDiff != 0){

        long long diference;

        // Recupera a origem antes de remover a raiz
        int origMaxDiference = paiHeap[0];

        long long maxDiference = getMaxValue();

        // Diminuir a maior diferença
        if(nums1[origMaxDiference] > nums2[origMaxDiference]){

            if(k2 > 0){
                nums2[origMaxDiference]++;
                k2--;
            }
            else if(k1 > 0){
                nums1[origMaxDiference]--;
                k1--;
            }
        }
        else{

            if(k2 > 0){
                nums2[origMaxDiference]--;
                k2--;
            }
            else if(k1 > 0){
                nums1[origMaxDiference]++;
                k1--;
            }
        }

        // Recalcular diferença
        diference = (long long) nums1[origMaxDiference]
                  - nums2[origMaxDiference];

        if(diference < 0){
            diference = -diference;
        }

        // Inserir novamente no heap
        insertValueOnHeap(diference, origMaxDiference);

        lastDiff = maxDiference;
    }

    // Somar os quadrados das diferenças
    long long sumOfSquaredDifference = 0;

    for(int i = 0; i < nums1Size; i++){

        long long diff = (long long) nums1[i] - nums2[i];

        if(diff < 0){
            diff = -diff;
        }

        sumOfSquaredDifference += diff * diff;
    }

    free(heap);
    free(paiHeap);

    return sumOfSquaredDifference;
}


// TESTE LOCAL
int main(){

    int k1 = 0;
    int k2 = 0;

    int nums1[4] = {1, 2, 3, 4};
    int nums2[4] = {2, 10, 20, 19};

    long long resultado = minSumSquareDiff(
        nums1, 4,
        nums2, 4,
        k1, k2
    );

    printf("RESULTADO: %lld\n", resultado);

    return 0;
}
