#include "stdio.h"
#include "stdlib.h"
#include "lista.h"
#include "string.h"


typedef struct agenda {
  t_lse* eventos;
} t_agenda;

typedef struct evento {
  int dia, mes, ano, horario, minutos;
  char descricao[140];
  char prioridade[10];
} t_evento;

t_evento* cria_evento(int dia, int mes, int ano, int horario, int minutos, char* descricao, char* prioridade){
  t_evento* novo_evento= malloc(sizeof(t_evento));
  novo_evento->dia= dia;
  novo_evento->mes= mes;
  novo_evento->ano = ano;
  novo_evento->horario= horario;
  novo_evento->minutos = minutos;
  strcpy(novo_evento->descricao, descricao);
  strcpy(novo_evento->prioridade, prioridade);

  return novo_evento;
  
}

void insere_ordenado_evento(t_agenda* agenda, t_evento* evento){
  inserir_ordenado(agenda->eventos, evento);
}

int comparar_evento(void*e1, void*e2){
  t_evento*ee1 = e1;
  t_evento*ee2 = e2;
  
  int a = ee1->ano - ee2->ano;
  int m = ee1->mes - ee2->mes;
  int d = ee1->dia - ee2->dia;
  int h = ee1->horario - ee2-> horario;
  int min = ee1->minutos - ee2->minutos;

  if (a != 0) {
      return a;
  } else if (m!=0) {
      return m;
  } else if (d!=0) {
      return d;
  } else if (h!=0) {
      return h;
  } else if (min!=0){
      return min;
  } else {
    return 0;
  }
}

void imprime_evento(void* ev) {
  t_evento* evento;

  evento = (t_evento*) ev;
  
  printf("%02d/%02d/%04d %02d:%02d %s %s\n\n", evento->dia, evento->mes, evento->ano, evento->horario, evento->minutos, evento->descricao, evento->prioridade);
}

t_agenda* cria_agenda() {
  t_agenda* agenda;

  agenda = (t_agenda*) malloc(sizeof(t_agenda));

  agenda->eventos = criar_lse(imprime_evento, comparar_evento);

  return agenda;
}

void mostra_agenda(t_agenda* agenda) {
  impressora_lse(agenda->eventos);
}

int num_eventos(t_agenda* agenda) {
  return num_elementos(agenda->eventos);
}

void*acessar_eventos(t_agenda*agenda, int pos){
  return acessar_lse(agenda->eventos, pos);
}
t_evento*remover_pela_chave(t_agenda*agenda, t_evento*evento){
  return remove_pela_chave(agenda->eventos, evento);
}

void alterar_evento(t_agenda* agenda, t_evento* chave, t_evento* eventoNovo){
  t_evento* evento;

  evento = remove_pela_chave(agenda->eventos, chave);

  if(evento) {
    inserir_ordenado(agenda->eventos, eventoNovo);
  }

}

void mostrar_proximo_evento(t_agenda*agenda){
  t_evento* evento;
  evento = acessar_eventos(agenda, 0);
  if(evento) {
    imprime_evento(evento);
  }
}

void remover_evento(t_agenda*agenda){
  remover_elemento_lse(agenda->eventos);
}

void imprime_num_eventos(t_agenda* agenda) {
  printf("%d\n", num_eventos(agenda));
}