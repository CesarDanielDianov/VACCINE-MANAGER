/* iaed25 - ist1114386 - project */
#ifndef VACINAS_H
#define VACINAS_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BUFMAX         65536
#define MAXNOME        50
#define MAXlote        20
#define MAXVAC         1000
#define ENVAC          "too many vaccines"
#define ENBATCH        "duplicate batch number"
#define IBATCH         "invalid batch"
#define NOBATCH        "no such batch"
#define IDATA          "invalid date"
#define INOME          "invalid name"
#define IQUANT         "invalid quantity"
#define EINVALID       "comando invalido"
#define ENOMEMORY      "Sem memoria."
#define NOVAC          "no such vaccine"
#define NOSTOK         "no stock"
#define NOUSER         "no such user"
#define ALRVAC         "already vaccinated"

#define ENVAC_PT       "muitas vacinas"
#define ENBATCH_PT     "número de lote duplicado"
#define IBATCH_PT      "lote inválido"
#define NOBATCH_PT     "lote inexistente"
#define IDATA_PT       "data inválida"
#define INOME_PT       "nome inválido"
#define IQUANT_PT      "quantidade inválida"
#define EINVALID_PT    "comando inválido"
#define ENOMEMORY_PT   "sem memória"
#define NOVAC_PT       "vacina inexistente"
#define NOSTOK_PT      "esgotado"
#define NOUSER_PT      "utente inexistente"
#define ALRVAC_PT      "já vacinado"
typedef struct tempo {
    int dia;
    int mes;
    int ano;
} tempo;
typedef struct vacinas {
    char *lote;
    tempo data;
    int doses;
    char *nome;
    int aplic;
    tempo dataAplic;
} vacinas;
typedef struct pessoas {
    vacinas tomada[MAXlote];
    char *nome;
    int vct;
} pessoas;
typedef struct Sys {
    int vac;
    vacinas inf[MAXVAC];
    tempo inicio;
    int psoas;               
    int capacid;   
    pessoas *utentes;        
    int lingua;
} Sys;

void aplic(Sys *sys);
void printeiro(Sys *sys, int idx);
void printeiro2(Sys *sys, int idx, int jdx);
int verifica_data(Sys *sys, tempo date);
static void free_memory(Sys *sys);
static void troca(vacinas *x, vacinas *y);
static void crono(Sys *sys);
static void alfa(Sys *sys);
static void ordn(Sys *sys);
int menor_data(Sys *sys, char *vacinas);
static void inoculacao(Sys *sys, char *pessoa, char *vacina, int menor);
static void apaga_info(Sys *sys, int psoa, int vac);
int findpessoa(Sys *sys, char *pessoa);
int findinoc(Sys *sys, char *pessoa, char *lote);
static void create_vacinas(Sys *sys, char *in);
static void muda_inicio(Sys *sys, char *in);
void lista(Sys *sys, char *in);
static void aplica(Sys *sys, char *in);
static void remover(Sys *sys, char *in);
static void lista_aplic(Sys *sys, char *in);
static void deletar(Sys *sys, char *in);
int main(int argc, char *argv[]);
#endif