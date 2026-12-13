#include <stdio.h>

#include "queue.h"

#define CHECKOUTS 3

int fila_mais_curta(Queue *filas[], int aberto[])
{
   int melhor = -1;
   int i;

   for (i = 0; i < CHECKOUTS; i++) {
      if (aberto[i] == 1) {
         if (melhor == -1) {
            melhor = i;
         } else if (q_size(filas[i]) < q_size(filas[melhor])) {
            melhor = i;
         }
      }
   }
   return melhor;
}

void imprime_final(Queue *filas[], int aberto[])
{
   int i, k, n, senha;

   printf("Situação final\n");
   for (i = 0; i < CHECKOUTS; i++) {
      n = q_size(filas[i]);
      if (aberto[i] == 0) {
         printf("Caixa %d: fechado\n", i);
      } else if (n == 0) {
         printf("Caixa %d: vazio\n", i);
      } else {
         printf("Caixa %d:", i);

         for (k = 0; k < n; k++) {
            senha = q_dequeue(filas[i]);
            printf(" %d", senha);
            q_enqueue(filas[i], senha);
         }
         printf("\n");
      }
   }
}

int main(void)
{
   Queue *filas[CHECKOUTS];
   int aberto[CHECKOUTS];
   char evento;
   int senha, caixa, destino, i;

   FILE *arquivo = fopen("events.txt", "r");
   if (arquivo == NULL) {
      fprintf(stderr, "Erro: não foi possível abrir events.txt\n");
      return 1;
   }

   for (i = 0; i < CHECKOUTS; i++) {
      filas[i] = q_create();
      aberto[i] = 1;
   }

   while (fscanf(arquivo, " %c", &evento) == 1) {
      if (evento == 'C') {
         fscanf(arquivo, "%d", &senha);
         destino = fila_mais_curta(filas, aberto);
         if (destino == -1) {
            fprintf(stderr, "Nenhum caixa aberto para o cliente %d\n", senha);
         } else {
            q_enqueue(filas[destino], senha);
            printf("Cliente %d -> caixa %d\n", senha, destino);
         }
      } else if (evento == 'A') {
         for (i = 0; i < CHECKOUTS; i++) {
            if (aberto[i] == 1) {
               if (q_size(filas[i]) > 0) {
                  senha = q_dequeue(filas[i]);
                  printf("Caixa %d atende %d\n", i, senha);
               } else {
                  printf("Caixa %d sem clientes\n", i);
               }
            }
         }
      } else if (evento == 'F') {
         fscanf(arquivo, "%d", &caixa);
         if (caixa < 0 || caixa >= CHECKOUTS || aberto[caixa] == 0) {
            fprintf(stderr, "Fechamento inválido: caixa %d\n", caixa);
         } else {
            aberto[caixa] = 0;
            destino = fila_mais_curta(filas, aberto);
            if (destino == -1) {
               aberto[caixa] = 1;
               fprintf(stderr, "Caixa %d é o último aberto\n", caixa);
            } else {
               printf("Caixa %d fechado\n", caixa);

               while (q_size(filas[caixa]) > 0) {
                  senha = q_dequeue(filas[caixa]);
                  destino = fila_mais_curta(filas, aberto);
                  q_enqueue(filas[destino], senha);
                  printf("Cliente %d -> caixa %d\n", senha, destino);
               }
            }
         }
      }
   }

   imprime_final(filas, aberto);

   for (i = 0; i < CHECKOUTS; i++) {
      q_free(filas[i]);
   }
   fclose(arquivo);
   return 0;
}
