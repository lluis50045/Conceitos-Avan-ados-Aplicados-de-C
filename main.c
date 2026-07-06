#include <stdio.h>
#include "agenda.h"

t_evento* lerEvento() {
  char descricao[140];
  char prioridade[10];
  int ano, mes, dia, hora, minutos, _;
  t_evento* evento;
  
  
 _ = scanf("%d%*c%d%*c%d%*c%d%*c%d%*c%s%*c%s", &dia, &mes, &ano, &hora, &minutos, descricao, prioridade);
  evento = cria_evento(dia, mes, ano, hora, minutos, descricao, prioridade);
  
  return evento;
}

t_evento* lerData() {
  int ano, mes, dia, hora, min, _;
  t_evento* evento;
  
  _ = scanf("%d%*c%d%*c%d%*c%d%*c%d%*c", &dia, &mes, &ano, &hora, &min);
  evento = cria_evento(dia, mes, ano, hora, min, "", "");
  
  return evento;
}

int lerComando(t_agenda* agenda){
  t_evento* evento;
  t_evento* eventoNovo;
  int comando, _;

  _ = scanf("%d%*c", &comando);

  switch (comando) {
    case 1:
      evento = lerEvento();
      insere_ordenado_evento(agenda, evento); // ok
      break;
    case 2:
      imprime_num_eventos(agenda); // ok
      break;
    case 3:
     mostrar_proximo_evento(agenda); // ok
      break;
    case 4:
      evento = lerData();
      eventoNovo = lerEvento();
       alterar_evento(agenda, evento, eventoNovo); // ok
    case 5:
      evento = lerData();
      remover_pela_chave(agenda, evento); // ok
      break;
    case 6:
      remover_evento(agenda); // ok
      break;
    case 7:
      mostra_agenda(agenda); // ok
      break;
    case -1:
      return 0;
  }

  return 1;
    
}

int main() {
  t_agenda* agenda;
  int flag = 1;

  agenda = cria_agenda();

  while(flag) {
    flag = lerComando(agenda);
  }
  
}