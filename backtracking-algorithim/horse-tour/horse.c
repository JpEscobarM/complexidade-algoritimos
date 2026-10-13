#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int cont=0;
int tab[8][8]={{0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0},
               {0,0,0,0,0,0,0,0}};

void mostra()
{
int i,j;
printf("Solução %d:\n\n",++cont);
for (i=0;i<8;i++){
   for (j=0;j<8;j++)
      printf("%2d ",tab[i][j]);
   printf("\n\n");
   }
printf("\n\n");
}

//movimentos possíveis do cavalo
int deltalin[8]={-2,-2,-1,-1,1,1,2,2};
int deltacol[8]={-1,1,-2,2,-2,2,-1,1};

int back(int nivel, int lin, int col)
{
tab[lin][col]=nivel;
if (nivel==64)
   {
   mostra();
   tab[lin][col]=0;
   return 1;
   }
int i;
for (i=0;i<8;i++)
   	{
    int nl=lin+deltalin[i];
    int nc=col+deltacol[i];
    if (nl<0 || nl>7 || nc<0 || nc>7) continue;
    if (tab[nl][nc]!=0) continue;
   	back(nivel+1,nl,nc);
   	}
tab[lin][col]=0;
return 0;
}

int main()
{
    time_t t1,t2;
    time(&t1);

   back(1,0,0);
    /* Trecho a ter o tempo medido */

    time(&t2);
	    printf("tempo total: %d segundos \n", (int)(t2-t1));
}
