#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "lista.h"

 typedef struct elemento_lse{
  void*carga_util;
  struct elemento_lse*prox;
}t_elemento_lse;


t_elemento_lse*criar_elemento(void*carga_util){
  t_elemento_lse*novo= malloc(sizeof(t_elemento_lse));
  novo->carga_util = carga_util;
  novo->prox = NULL;
  //printf("Criando: %p %p %p\n", novo, novo->carga_util, novo->prox);
  return novo;
}

typedef struct lse{
  t_elemento_lse*start;
  t_elemento_lse*end;
  t_printer_lse printer;
  t_compare_lse compare;
  int tam;
} t_lse;

t_lse* criar_lse(t_printer_lse printer, t_compare_lse compare){
  t_lse*novo = malloc(sizeof(t_lse));
  novo->start= novo->end = NULL;
  novo->tam = 0;
  novo->printer = printer;
  novo->compare = compare;
  return novo;
}

void inserir_inicio_lse(t_lse*lse, void*carga_util){
  
  t_elemento_lse* aux = criar_elemento(carga_util);
  
  if(lse->start == NULL){
    lse->end = aux;
  }
  
  aux->prox = lse->start;
  lse->start = aux;
  lse->tam++;
}


void inserir_elemento_final(t_lse*lse, void* carga_util){

  t_elemento_lse* novo = criar_elemento(carga_util);

  if(lse->start == NULL) {
    lse->start = novo;
    lse->end = novo;
    
  } else {
    
    lse->end->prox = novo;
    lse->end = novo;
    
  }
}

void* remover_elemento_lse(t_lse*lse){
  
  void* carga = NULL;
  t_elemento_lse* aux = lse->start;

  if(aux != NULL) {
    
    carga = aux->carga_util;
    lse->start = aux->prox;

    if(aux->prox == NULL) {
      
      lse->end = NULL;
      
    }
    
    lse->tam--;
    free(aux);
  }

  return carga;
  
}

void* acessar_lse(t_lse*lse, int pos){
  pos = (pos>lse->tam?pos%lse->tam:pos);
  t_elemento_lse*cam = lse->start;
  void*carga_util;
    if(lse->start){
      int j = 1;
        while(j<pos){
          cam = cam->prox;
          j++;
        }
      carga_util = cam->carga_util;
    }
  return carga_util;
}

void inserir_ordenado(t_lse*l, void* carga){
  t_elemento_lse* aux = l->start;
  t_elemento_lse* novo = criar_elemento(carga);
  
  if(aux == NULL) {
    inserir_inicio_lse(l, carga);
  } else {

    if(l->compare(aux->carga_util, carga) > 0) {
      inserir_inicio_lse(l, carga);
    } else {
  
      while(aux->prox && l->compare(aux->prox->carga_util, carga) < 0) { aux = aux->prox; }

      novo->prox = aux->prox;
      aux->prox = novo;
      l->tam++;
    }
  }
}

void impressora_lse(t_lse*lse){
  t_elemento_lse*cam = lse->start;
    while(cam){
      lse->printer(cam->carga_util);
      cam = cam ->prox;
    }
}

int num_elementos(t_lse* lse) {
  return lse->tam;
}

void*remove_pela_chave(t_lse* l, void* evento) {
    t_elemento_lse* aux = l->start;
    void* carga = NULL;
    t_elemento_lse* tmp;

    if (aux) {
        if (l->compare(aux->carga_util, evento) == 0) {
            carga = aux->carga_util;
            l->start = aux->prox;
            free(aux);
            l->tam--;
            return carga;
        }

        while (aux->prox) {
            if (l->compare(aux->prox->carga_util, evento) == 0) {
                tmp = aux->prox;
                aux->prox = tmp->prox;
                carga = tmp->carga_util;
                free(tmp);
                l->tam--;
                return carga;
            }
            aux = aux->prox;
        }
    }

    return NULL;
}
