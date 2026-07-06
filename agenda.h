typedef struct evento t_evento;
typedef struct agenda t_agenda;


t_evento* cria_evento(int dia, int mes, int ano, int horario, int minutos, char* descricao, char* prioridade);

void insere_ordenado_evento(t_agenda* agenda, t_evento* evento);

int comparar_evento(void*e1, void*e2);

void imprime_evento(void* ev);

t_agenda* cria_agenda();

void mostra_agenda(t_agenda* agenda);

int num_eventos(t_agenda* agenda);

void* acessar_eventos(t_agenda*agenda, int pos);

void alterar_evento(t_agenda* agenda, t_evento* chave, t_evento* eventoNovo);

t_evento*remover_pela_chave(t_agenda*agenda, t_evento*chave);

void remover_evento(t_agenda* agenda);

void mostrar_proximo_evento(t_agenda*agenda);

void imprime_num_eventos(t_agenda* agenda);