typedef void (*t_printer_lse) (void*);
typedef int (*t_compare_lse) (void*, void*);

typedef struct lse t_lse;

t_lse* criar_lse(t_printer_lse printer, t_compare_lse);

void inserir_inicio_lse(t_lse*lse, void* carga_util);

void inserir_elemento_final(t_lse*lse, void*carga_util);

void* remover_elemento_lse(t_lse*lse);

void* acessar_lse(t_lse*lse, int pos);

void impressora_lse(t_lse*lse);

void inserir_ordenado(t_lse*l, void* carga);

int num_elementos(t_lse* lse);

void* remove_pela_chave(t_lse*lse, void*carga_util);