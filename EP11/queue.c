#include "queue.h"

#include <stdio.h>
#include <stdlib.h>

struct queue_node {
   int senha;
   struct queue_node *next;
};

struct queue {
   struct queue_node *first;
   struct queue_node *last;
   int size;
};

Queue *q_create(void)
{
   Queue *q = malloc(sizeof(struct queue));
   if (q == NULL) {
      fprintf(stderr, "Erro: sem memória\n");
      exit(1);
   }

   q->first = NULL;
   q->last = NULL;
   q->size = 0;
   return q;
}

void q_enqueue(Queue *q, int x)
{
   struct queue_node *novo = malloc(sizeof(struct queue_node));
   if (novo == NULL) {
      fprintf(stderr, "Erro: sem memória\n");
      exit(1);
   }
   novo->senha = x;
   novo->next = NULL;

   if (q->size == 0) {
      q->first = novo;
      q->last = novo;
   } else {
      q->last->next = novo;
      q->last = novo;
   }
   q->size = q->size + 1;
}

int q_dequeue(Queue *q)
{
   struct queue_node *removido = q->first;
   int x = removido->senha;

   q->first = removido->next;

   if (q->first == NULL) {
      q->last = NULL;
   }
   q->size = q->size - 1;

   free(removido);
   return x;
}

int q_size(Queue *q)
{
   return q->size;
}

void q_free(Queue *q)
{
   struct queue_node *atual = q->first;
   while (atual != NULL) {
      struct queue_node *proximo = atual->next;
      free(atual);
      atual = proximo;
   }

   free(q);
}
