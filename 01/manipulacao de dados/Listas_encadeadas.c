#include <stdio.h>

#include <stdlib.h>

typedef struct No {

    int chave;

    struct No *prox;

}

No;

No *buscar(No *cabeca,No **ant,int chave) {

    *ant=cabeca;

    No *atual=cabeca->prox;

    while(atual && atual->chave<chave) {

        *ant=atual;

        atual=atual->prox;

    }

    return atual && atual->chave==chave?atual:NULL;

}

int inserir(No *cabeca,int chave) {

    No *ant;

    if(buscar(cabeca,&ant,chave)) return 0;

    No *novo=malloc(sizeof *novo);

    if(!novo) return 0;

    novo->chave=chave;

    novo->prox=ant->prox;

    ant->prox=novo;

    return 1;

}

int remover(No *cabeca,int chave) {

    No *ant,*atual=buscar(cabeca,&ant,chave);

    if(!atual) return 0;

    ant->prox=atual->prox;

    free(atual);

    return 1;

}

void listar(No *cabeca) {

    for(No *p=cabeca->prox;p;p=p->prox) printf("%d -> ",p->chave);

    puts("NULL");

}

int main(void) {

    No cabeca= {

        0,NULL

    }

    ,*ant;

    inserir(&cabeca,30);

    inserir(&cabeca,10);

    inserir(&cabeca,20);

    inserir(&cabeca,40);

    listar(&cabeca);

    if(buscar(&cabeca,&ant,20)) puts("20 encontrado");

    remover(&cabeca,20);

    listar(&cabeca);

    while(cabeca.prox) remover(&cabeca,cabeca.prox->chave);

    return 0;

}
 