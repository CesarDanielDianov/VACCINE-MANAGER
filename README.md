# VACCINE-MANAGER
  Sistema de gestão de vacinas e inoculações desenvolvido em C no âmbito da disciplina de Introdução aos Algoritmos e Estruturas de Dados (IAED).
  Permite gerir lotes de vacinas, aplicar doses a utentes e controlar o estado do sistema ao longo do tempo.

#FUNCIONALIDADES / COMANDOS:
q → termina o programa
c → cria um novo lote de vacina (nome, lote, validade, número de doses)
l → lista vacinas disponíveis (todas ou por nome)
a → aplica uma dose a um utente, respeitando validade, stock e regras de vacinação
r → remove um lote ou torna indisponíveis as doses restantes
d → apaga registos de aplicações (por utente, data ou lote)
u → lista aplicações (todas ou de um utente específico)
t → avança o tempo simulado do sistema
Controlo de erros (ex: lote inválido, sem stock, utente inexistente, datas inválidas)
Gestão dinâmica de memória sem uso de variáveis globais

#FERRAMENTAS USADAS:
Linguagem C
Bibliotecas standard: stdio.h, stdlib.h, string.h, ctype.h
Ambiente Linux
