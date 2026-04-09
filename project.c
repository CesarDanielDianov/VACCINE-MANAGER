/* iaed25 - ist1114386 - project */
#include "projecto.h"
//AUXILIARES DO CODIGO PRINCIPAL
/*! 
 * \brief ATRIBUI O VALOR 0 PARA USOS(APLIC) DE TODAS AS VACINAS RECEM CRIADAS.
 * \param sys PONTEIRO SYS COM TODAS AS INFORMAÇOES DO SISTEMA          
 */
void aplic(Sys *sys) {
    for (int i=0; i<sys->vac;i++){
		sys->inf[i].aplic = 0;}}
/*! 
 * \brief PRINTA NOME LOTE DATA DOSES E USOS(APLIC) DE UMA VACINA
 * \param sys PONTEIRO SYS COM TODAS AS INFORMAÇOES DO SISTEMA
 * \param idx INDICE DA VACINA NO SISTEMA            
 */
void printeiro(Sys *sys, int idx) {
	vacinas vc=sys->inf[idx];
	printf("%s %s %02d-%02d-%04d %d %d\n", vc.nome, vc.lote,
			vc.data.dia,vc.data.mes,vc.data.ano,vc.doses,vc.aplic);}
 /*! 
 * \brief PRINTA NOME DA PESSOA ,LOTE E DATA EM QUE A VACINA É APLICADA
 * \param sys PONTEIRO SYS COM TODAS AS INFORMAÇOES DO SISTEMA
 * \param idx INDICE DA PESSOA NO SISTEMA 
 * \param jdx INDICE DA VACINA NA PESSOA         
 */           	
void printeiro2(Sys *sys,int idx,int jdx){
	tempo d = sys->utentes[idx].tomada[jdx].dataAplic;
	printf("%s %s %02d-%02d-%04d\n", sys->utentes[idx].nome,sys->utentes[idx].tomada[jdx].lote,
		d.dia,d.mes,d.ano);}
 /*! 
 * \brief VERIFICA SE A DATA É VALIDA 
 *  VERIFICA SE O DIA,O MES,E O ANO SAO REAIS E SE É SUPERIOR OU IGUAL À DATA DO SISTEMA
 * \param sys PONTEIRO SYS COM TODAS AS INFORMAÇOES DO SISTEMA
 * \param date DATA QUE SERÁ VERIFICADA        
 */  
int verifica_data(Sys *sys, tempo date) {
	tempo ini=sys->inicio;
    if (date.ano<ini.ano||date.mes>12 ||(date.ano == ini.ano && date.mes < ini.mes) || 
        (date.ano == ini.ano && date.mes == ini.mes && date.dia < ini.dia)) {return 0;}
    switch (date.mes) {
        case 1:case 3:case 5:case 7:case 8:case 10:case 12:
            if (date.dia>31){return 0;}break;
        case 4: case 6: case 9: case 11:
            if (date.dia>30){return 0;}break;
        case 2:
            if ((date.ano%4==0 && date.ano%100!=0) || (date.ano%400==0)){
                if (date.dia>29){return 0;}
            } else {if (date.dia > 28) { return 0; }}
            break; 
    }return 1;
}
 /*! 
 * \brief DÁ FREE EM TUDO QUE FOI ALOCADO DINAMICAMENTE.
    FREE AOS PONTEIROS DE; NOME E LOTE DAS VACINAS,NOMES DOS UTENTES,NOME E LOTE DAS VACINAS APLICADAS 
    A UTENTES,E FREE AO PONTEIRO DO VETOR DINAMICO DOS UTENTES
 * \param sys PONTEIRO SYS COM TODAS AS INFORMAÇOES DO SISTEMA     
 */ 
static void free_memory(Sys *sys) {
    for (int i=0;i<sys->vac;i++) {
        free(sys->inf[i].nome);free(sys->inf[i].lote);}
    for (int i=0;i<sys->psoas;i++) { 
        free(sys->utentes[i].nome); 
        for (int j=0;j<sys->utentes[i].vct;j++) {
            free(sys->utentes[i].tomada[j].lote);free(sys->utentes[i].tomada[j].nome);}
        }free(sys->utentes);
}
 /*! 
 * \brief FAZ A TROCA DAS LOCALIZAÇOES DAS VACINAS
 * \param x PONTEIRO PARA VACINA
 * \param y PONTEIRO PARA VACINA        
 */ 
static void troca(vacinas *x, vacinas *y) {
    vacinas z = *x;*x = *y;*y = z;}
 /*! 
 * \brief ORDENA AS VACINAS POR ORDEM CRONOLOGICA
 * COMPARA A DATA DE CADA VACINA COM A DATA DA SEGUINTE,SE A VACINA1 TIVER UMA DATA SUPEIROR
 * À DATA DA VACINA 2,CHAMAMOS troca E TROCAMOS A LOCALIZAÇAO DAS VACINAS(BUBBLE SORT)
 * \param sys PONTEIRO PARA O SISTEMA    
 */ 
static void crono(Sys *sys) {
    int i=0, swap=0;
    do {swap = 0;
        for (i=0;i<sys->vac-1;i++) {
			tempo d1=sys->inf[i].data;tempo d2=sys->inf[i+1].data;
            if ((d1.ano > d2.ano) ||(d1.ano == d2.ano && d1.mes > d2.mes) ||
                (d1.ano == d2.ano && d1.mes == d2.mes && d1.dia > d2.dia)) {
                troca(&sys->inf[i],&sys->inf[i+1]);
                swap=1;}}
    }while(swap);
}
 /*! 
 * \brief ORDENA AS VACINAS POR ORDEM ALFABETICA DOS LOTES PARA VACINAS COM MSM DATA
 *  O CRITERIO PARA FAZER A TROCA É SE LOTE DE i TIVER A PRIMEIRA LETRA COM CODIGO ASCII SUPERIOR 
 *  AO LOTE DE INDICE i+1,CASO TENHAM MSM CODIGO,PASSA PARA A PROXIMA LETRA DE AMBOS
 * \param sys PONTEIRO PARA O SISTEMA    
 */ 
static void alfa(Sys *sys) {
    int swap;
    do {swap=0;
        for (int i=0;i<sys->vac-1;i++) {
			tempo d1=sys->inf[i].data;tempo d2=sys->inf[i+1].data;
            if (d1.ano == d2.ano && d1.mes == d2.mes && d1.dia == d2.dia &&
                (strcmp(sys->inf[i].lote, sys->inf[i+1].lote)>0)) {
                troca(&sys->inf[i],&sys->inf[i+1]);swap=1;}   
        }
    }while (swap);
}
 /*! 
 * \brief FUNÇAO QUE 'ORDENA' E PRINTA TODAS AS VACINAS ORDENADAS
 *  CHAMA PRIMEIRO crono PARA ORDENAR CRONOLOGICAMENTE E DEPOIS alfa PARA ORDENAR ALFABETICAMENTE 
 *  ESTA FUNÇAO É CHAMADA EM lista QUANDO NAO HA ARGUMENTOS PARA ALEM DE q
 * \param sys PONTEIRO PARA O SISTEMA    
 */ 
static void ordn(Sys *sys) {
    crono(sys);alfa(sys);
    for(int t=0;t<sys->vac;t++){printeiro(sys,t);}
}
 /*! 
 * \brief SACA A VACINA CORRESPONDETE MAIS ANTIGA
 *  NO CICLO FOR,CASO SE ENCONTRE UMA VACINA MAIS ANTIGA COM O MSM NOME
 *  A VARIAVEL menord(MENOR DATA) É ATUALIZADA.NO FINAL DO CICLO É DEVOLVIDO O INDICE DA VACINA 
 *  MAIS ANTIGA
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param vacina STRING DO NOME DA VACINA
 */ 
int menor_data(Sys *sys, char *vacinas) {
    tempo menord;
    menord.ano=9999;menord.mes=13;menord.dia=32;int menor=-1;
    for (int i=0;i<sys->vac;i++){
		tempo d=sys->inf[i].data;tempo m=menord;
        if (strcmp(sys->inf[i].nome,vacinas)==0 && 
			verifica_data(sys,d)==1 && sys->inf[i].doses>0) {
            if ((d.ano<m.ano) ||(d.ano==m.ano && d.mes<m.mes) ||
                (d.ano==m.ano && d.mes==m.mes && d.dia<m.dia)) {
                menord=d;menor=i;
            }
        }
    }return menor;
}
 /*! 
 * \brief ADICIONA UMA VACINA NAS INFORMAÇOES DO UTENTE E ADICIONA SE O UTENTE(INOCULAÇAO)
 *  SE A PESSOA JA EXISTIR NO SISTEMA,VERIFICA SE SE A VACINA JA FOI TOMADA HOJE.
 *  CASO NAO TENHA SIDO TOMADA,A FUNÇAO FAZ A INOCULAÇAO DA VACINA MAIS ANTIGA NA PESSOA.
 *  CASO JA TENHA TOMADO,A FUNÇAO DA RETURN.
 *  SE A PESSOA NAO EXISTIR AINDA NO REGISTO DO SISTEMA,FAZ SE REALLOC DO VETOR DINAMICO,ADICIONANDO SE
 *  ESSA PESSOA AO SISTEMA,ASSIM COMO A VACINA QUE ESTA A RECEBER
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param pessoa STRING DO NOME DA PESSOA
 * \param vacina STRING DO NOME DA VACINA
 * \param menor INDICE SACADO EM menor_data (INDICE DA VACINA MAIS ANTIGA QUE VAI SER APLICADA)
 */ 
static void inoculacao(Sys *sys, char *pessoa, char *vacina, int menor) {
    for (int i=0;i<sys->psoas;i++) {
        if (strcmp(sys->utentes[i].nome, pessoa) == 0){
            for (int j=0;j<sys->utentes[i].vct;j++) {
				tempo dp=sys->utentes[i].tomada[j].dataAplic;tempo d=sys->inicio;
                if (strcmp(sys->utentes[i].tomada[j].nome, vacina) == 0 &&
					d.dia == dp.dia&&d.mes == dp.mes &&d.ano == dp.ano) {
                    puts(sys->lingua == 0 ? ALRVAC : ALRVAC_PT);return;}
            }
            int j = sys->utentes[i].vct;
			sys->utentes[i].tomada[j].nome = strdup(vacina);
            sys->utentes[i].tomada[j].lote = strdup(sys->inf[menor].lote);
            sys->utentes[i].tomada[j].data = sys->inf[menor].data;
            sys->utentes[i].tomada[j].dataAplic = sys->inicio;
            sys->utentes[i].tomada[j].aplic++;sys->inf[menor].doses--;
			sys->inf[menor].aplic++;sys->utentes[i].vct++;
            printf("%s\n", sys->inf[menor].lote);return;
        }
    }
    if (sys->psoas==sys->capacid){
		sys->capacid +=15;
        pessoas *temp = realloc(sys->utentes, sys->capacid * sizeof(pessoas));
		sys->utentes = temp;}
		
    int i = sys->psoas;
    sys->utentes[i].nome = strdup(pessoa);sys->utentes[i].vct = 0;
    sys->utentes[i].tomada[0].nome = strdup(vacina);
    sys->utentes[i].tomada[0].lote = strdup(sys->inf[menor].lote);
    sys->utentes[i].tomada[0].data = sys->inf[menor].data;
    sys->utentes[i].tomada[0].dataAplic = sys->inicio;
    sys->utentes[i].tomada[0].aplic = 1;sys->utentes[i].vct = 1;
    sys->inf[menor].aplic++;sys->inf[menor].doses--;
    printf("%s\n", sys->inf[menor].lote);sys->psoas++;return;
}
 /*! 
 * \brief APAGA O REGISTO DE INOCULAÇAO DE UMA VACINA NUMA PESSOA
 * DA FREE AOS PONTEIROS DO NOME E DO LOTE DA VACINA EM QUESTAO,E PASSA AS RESTANTES VACINAS 1
 * IDNICE A BAIXO,DECREMENTANDO TMB O NUMERO DE VACINAS DA PESSOA
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param psoa INDICE DA PESSOA
 * \param vac INDICE DA VACINA
 */ 
static void apaga_info(Sys *sys,int psoa,int vac) {
    free(sys->utentes[psoa].tomada[vac].nome);
    free(sys->utentes[psoa].tomada[vac].lote);
    for (int j=vac;j<sys->utentes[psoa].vct-1;j++) {
        sys->utentes[psoa].tomada[j]=sys->utentes[psoa].tomada[j+1];}  
	sys->utentes[psoa].vct--; 
}
 /*! 
 * \brief VERIFICA SE A PESSOA EXISTE(DEVOLVENDO O INDICE EM CASO AFIRMATIVO)
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param pessoa STRING DE NOME DA PESSOA
 */ 
int findpessoa(Sys *sys, char *pessoa) {
    for (int i=0;i<sys->psoas;i++) {
        if (strcmp(pessoa,sys->utentes[i].nome)== 0) {
            return i;}
    }return -1;
}
 /*! 
 * \brief VERIFICA SE UMA A VACINA FOI TOMADA PELO UTENTE
 * (UTILIZA findpessoa COMO AUXILIAR)
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param pessoa STRING DE NOME DA PESSOA
 * \param lote STRING DO LOTE DA VACINA
 */ 
int findinoc(Sys *sys, char *pessoa, char *lote) {
    int idx = findpessoa(sys, pessoa);
    for (int i = 0; i < sys->utentes[idx].vct; i++) {
        if (strcmp(sys->utentes[idx].tomada[i].lote,lote) == 0) {return 0;}
    }return 1;
}
/////////////////////CODIGO E FUNÇOES PRINCPAIS///////////////////

//FUNÇAO C
 /*! 
 * \brief ADICIONA UMA VACINA NOVA E TODAS AS SUAS INFORMAÇOES
 * A VACINA PASSA POR UMA SERIE DE VERIFICAÇOES PARA VER SE É VALIDA,
 * CASO SEJE VALIDA,SAO ADICONADOS TODAS AS INFORMAÇOES QUE VIERAM DO INPUT 
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void create_vacinas(Sys *sys, char *in) {
    char lote[MAXlote + 1];
    tempo data;
    int doses, i = 0;
    char nome[MAXNOME + 1];
    // comando invalido
    if (sscanf(in, "%*s %s %d-%d-%d %d %[^\n]", lote, &data.dia, &data.mes, &data.ano, &doses, nome) != 6) {
        puts(sys->lingua == 0 ? EINVALID : EINVALID_PT);return;}
    // invalid batch
    int length2 = strlen(lote);
    for (i = 0; i < length2; i++) {
        if ((!isxdigit(lote[i]) || (lote[i] >= 'a' && lote[i] <= 'f') || length2 >= MAXlote - 1)) {
            puts(sys->lingua == 0 ? IBATCH : IBATCH_PT);return;}}
    // duplicated batch
    if (sys->vac > 0) {
        for (i = 0; i < sys->vac; i++) { 
            if (!strcmp(lote, sys->inf[i].lote)) {
                puts(sys->lingua == 0 ? ENBATCH : ENBATCH_PT);return;}}}
    // invalid date
    if (verifica_data(sys, data) == 0) {
        puts(sys->lingua == 0 ? IDATA : IDATA_PT);return;}
    // invalid quantity
    if (doses <= 0) {
        puts(sys->lingua == 0 ? IQUANT : IQUANT_PT);return;}
    // invalid name
    int length = strlen(nome);
    for (i = 0; i < length; i++) {
        if (isspace(nome[i]) || length >= MAXNOME - 1) {
            puts(sys->lingua == 0 ? INOME : INOME_PT);return;}}
    // too many vaccines
    if (sys->vac >= MAXVAC) {
        puts(sys->lingua == 0 ? ENVAC : ENVAC_PT);return;}
	//	
    sys->inf[sys->vac].data = data;sys->inf[sys->vac].doses = doses;
    sys->inf[sys->vac].nome = strdup(nome);sys->inf[sys->vac].lote = strdup(lote);
    printf("%s\n", sys->inf[sys->vac].lote);
    sys->vac++;aplic(sys);
}
 
 //FUNÇAO T
 /*! 
 * \brief MUDA A DATA DO SISTEMA (PARA O FUTURA,NUNCA PARA O PASSADO)
 * VERIFICA SE A DATA É VALIDA ,SE FOR A DATA DO SISTEMA É ATUALIZADA
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void muda_inicio(Sys *sys, char *in) {
    tempo data;
    if (sscanf(in, "%*s %d-%d-%d", &data.dia, &data.mes, &data.ano) != 3) {
        puts(sys->lingua == 0 ? EINVALID : EINVALID_PT);return;}
    if (verifica_data(sys, data) == 0) {
        puts(sys->lingua == 0 ? IDATA : IDATA_PT);return;}
    sys->inicio.dia = data.dia;
    sys->inicio.mes = data.mes;
    sys->inicio.ano = data.ano;
    printf("%02d-%02d-%04d\n", sys->inicio.dia, sys->inicio.mes, sys->inicio.ano);
}

//FUNÇAO L
/*! 
 * \brief LISTA VACINAS
 * SE NAO RECEBER NADA PARA ALEM DE q,DEVOLVE TODAS AS VACINAS E SUAS INFORMAÇOES ORDENADAS POR ORDEM 
 * CRONOLOGICA E ALFABETICA(EM CASO DE VACINAS COM DATAS IGUAIS),
 * SE RECEBER UM NOME,IMPRIME AS VACINAS NO SISTEMA COM ESSE MSM NOME
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
void lista(Sys *sys, char *in) {
    char nomes[BUFMAX];
    int state = 0;
    if (sscanf(in, "%*s %[^\n]", nomes) != 1) {ordn(sys);} 
	else {
        char *token = strtok(nomes, " ");
        while (token != NULL) {
            state = 0;
            for (int i = 0; i < sys->vac; i++) {
                if (strcmp(sys->inf[i].nome, token) == 0) {
                    printeiro(sys, i);
                    state = 1;
                    break;}
				}
            if (state == 0) {printf("%s: %s\n", token, sys->lingua == 0 ? NOVAC : NOVAC_PT);}
        token = strtok(NULL, " ");}
    }
}

//FUNÇAO A
/*! 
 * \brief FAZ A INOCULAÇAO (APLICA A VACINA MAIS ANTIGA NUM UTENTE)
 * CASO O UTENET NAO EXISTA ,É ADICIONADO AO SISTEMA
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void aplica(Sys *sys, char *in) {
    int menor = -1;
    char pessoa[200 + 1] = "";
    char vacina[MAXNOME + 1] = "";
    if (sscanf(in, "%*s \"%[^\"]\" %s", pessoa, vacina) != 2) {
        if (sscanf(in, "%*s %s %s", pessoa, vacina) != 2) {
            puts(sys->lingua == 0 ? EINVALID : EINVALID_PT);return;}
    }
    menor = menor_data(sys, vacina);
    if (menor == -1) {puts(sys->lingua == 0 ? NOSTOK : NOSTOK_PT);return;}
    inoculacao(sys, pessoa, vacina, menor);
}

//FUNÇAO R
/*! 
 * \brief APAGA UM VACINA DO SISTEMA CASO TENHA 0 USOS OU
 * DEVOLVE O NUEMERO DE USOS QUE A VACINA TINHA E PASSA AS DOSES A 0
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void remover(Sys *sys, char *in) {
    char lote[MAXlote + 1];
	if (sscanf(in, "%*s %s", lote) == 0) {
        printf("%s: %s",lote,sys->lingua==0 ? EINVALID:EINVALID_PT);return;}
    for (int i=0;i<sys->vac;i++) {
        if (strcmp(sys->inf[i].lote,lote)==0 && sys->inf[i].aplic==0 && i!=sys->vac) {
            int ndoses = sys->inf[i].aplic;

            for (int j=i;j<sys->vac-1;j++) {
				sys->inf[j] = sys->inf[j+1];}
			sys->vac--;printf("%d\n",ndoses);return;}
        
			if (strcmp(sys->inf[i].lote, lote) == 0 && sys->inf[i].aplic == 0 && i == sys->vac) {
				int ndoses = sys->inf[i].aplic;
				free(sys->inf[i].lote);free(sys->inf[i].nome);
				sys->inf[i].lote = NULL;sys->inf[i].nome = NULL;
				sys->inf[i].data =(tempo){0, 0, 0};
				sys->inf[i].doses = 0;sys->inf[i].aplic = 0;
				sys->vac--;printf("%d\n", ndoses);return;
			}
			if (strcmp(sys->inf[i].lote, lote) ==0 && sys->inf[i].aplic>0) {
				int ndoses = sys->inf[i].aplic;
				sys->inf[i].doses =0;printf("%d\n", ndoses);return;}
    }
        printf("%s: %s\n",lote,sys->lingua==0 ?NOBATCH:NOBATCH_PT);return;
}

//FUNÇAO U
/*! 
 * \brief LISTA TODAS AS APLICAÇOES DE VACINA NO UTENTE INDICAO
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void lista_aplic(Sys *sys, char *in) {
    char pessoa[50+1] = "";
    if (sscanf(in, "%*s \"%[^\"]\"", pessoa)!=1) {
        if (sscanf(in, "%*s %s", pessoa)!=1) {
            for (int i = 0; i < sys->psoas; i++) {
				pessoas p=sys->utentes[i];
                for (int j = 0; j < sys->utentes[i].vct; j++) {
					tempo d=sys->utentes[i].tomada[j].dataAplic;
                    if (d.dia == 0 &&d.mes == 0 &&d.ano == 0) {
                        printf("%s %s 01-01-2025\n", p.nome, p.tomada[j].lote);
                        break;}
        	printeiro2(sys,i,j);}}return;}
	}
    for (int i = 0; i < sys->psoas; i++) {
        if (strcmp(sys->utentes[i].nome, pessoa) == 0 && sys->utentes[i].vct > 0) {
            for (int j = 0; j < sys->utentes[i].vct; j++) {
                printeiro2(sys,i,j);}return;}
    }printf("%s: ", pessoa);puts(sys->lingua==0 ?NOUSER:NOUSER_PT);return;
}

//FUNÇAO D
/*! 
 * \brief APAGA REGISTO DE APLICAÇAO DA VACINA 
 * A FUNÇAO TEM 3 CASOS :
 * 1-APENAS NOME DE UTENTE;APAGA TODAS AS APLICAÇOES DE VACINAS DESSE UTENTE
 * 2-NOME E DATA;APAGA TODAS AS APLICAÇOES DE VACINAS DO UTENTE NO DIA INDICADO
 * 3-NOME DATA E LOTE;APAGA AS APLICAÇOES DA VACINA CORRESPONDETE NO DIA INDICADO
 * \param sys PONTEIRO PARA O SISTEMA 
 * \param in STRING DO INPUT 
 */ 
static void deletar(Sys *sys, char *in) {
    char pessoa[200+1] = "";char lote[MAXlote+1] = "";
    tempo data;int estado=0;int deleted=0;int correta=0;
    estado = sscanf(in,"%*s %s %d-%d-%d %s",pessoa,&data.dia,&data.mes,&data.ano,lote);
    if (findpessoa(sys,pessoa)==-1) {
        printf("%s: ",pessoa);puts(sys->lingua==0 ?NOUSER:NOUSER_PT);return;}

    int idx = findpessoa(sys, pessoa);
    if (estado==1) {
        for (int j=0;j<sys->utentes[idx].vct;j++) {
            deleted =deleted+(sys->utentes[idx].tomada[j].aplic);
            apaga_info(sys,idx,j);j--;
        }printf("%d\n", deleted);return;}

    if (strcmp(sys->utentes[idx].nome, pessoa)==0 && estado==4) {  // COM DATA E SEM LOTE
        for (int j = 0; j < sys->utentes[idx].vct; j++) {
            tempo datainoc = sys->utentes[idx].tomada[j].dataAplic;
            if (datainoc.dia == data.dia && datainoc.mes == data.mes && datainoc.ano == data.ano) {
                apaga_info(sys,idx,j);
                j--;deleted++;}	
        }printf("%d\n", deleted);return;}

    if (strcmp(sys->utentes[idx].nome, pessoa) ==0 &&estado==5) {  // COM DATA E COM LOTE
        if (findinoc(sys, pessoa, lote)==1){
            printf("%s: ",lote);puts(sys->lingua==0 ?NOBATCH:NOBATCH_PT);return;}

        for (int j=0;j<sys->utentes[idx].vct;j++) {
            tempo datainoc = sys->utentes[idx].tomada[j].dataAplic;
            if (strcmp(lote, sys->utentes[idx].tomada[j].lote) == 0 &&
                datainoc.dia == data.dia && datainoc.mes == data.mes && datainoc.ano == data.ano) {
                correta = 1;apaga_info(sys,idx,j);j--;deleted++;}
            if (correta == 0) {puts(sys->lingua==0 ?IDATA:IDATA_PT);return;}
            printf("%d\n", deleted);return;}
    }
}

//INT MAIN
/*! 
 * \brief FUNÇÃO PRINCIPAL QUE GERENCIA O SISTEMA DE VACINAS.
 * É RESPONSÁVEL POR INICIAR O SISTEMA DE VACINAS, CONFIGURAR A LÍNGUA (SE FOR DADO COMO ARGUMENTO) 
 * DEPENDENDO DO COMANDO FORNECIDO PELO USUÁRIO, A FUNÇÃO INVOGA AS FUNÇÕES QUE PODEM;

 * CRIAR VACINAS, LISTAR VACINAS, APLICAR VACINAS A UTENTES, REMOVER VACINAS, ALTERAR A DATA DE INÍCIO, 
 * LISTAR VACINAS APLICADAS, OU APAGAR VACINAS DE UTENTES. 
 */
int main(int argc, char *argv[]) {
    char buf[BUFMAX];
    Sys sys;sys.lingua = 0;
    if(argc == 2 && strcmp(argv[1], "pt") == 0){sys.lingua = 1;}

    sys.inicio.dia = 1;sys.inicio.mes = 1;sys.inicio.ano = 2025;
    sys.vac = 0;sys.psoas = 0;

    sys.capacid=1;sys.utentes = malloc(sys.capacid * sizeof(pessoas));
 

    while (fgets(buf, BUFMAX, stdin))
        switch (buf[0]) {
            case 'q': break;
            case 'c': create_vacinas(&sys, buf); break;
            case 'l': lista(&sys, buf); break;
            case 'a': aplica(&sys, buf); break;
            case 'r': remover(&sys, buf); break;
            case 't': muda_inicio(&sys, buf); break;
            case 'u': lista_aplic(&sys, buf); break;
            case 'd': deletar(&sys, buf); break;
        }free_memory(&sys);return 0;
}
