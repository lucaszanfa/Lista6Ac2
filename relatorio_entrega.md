# Lista 6 - Medicao de Desempenho, perf e SPEC

## 1. Introducao

O objetivo desta atividade foi medir tempo de execucao em linguagens diferentes, analisar o comportamento arquitetural do programa em C com `perf`, e comparar maquinas distintas por meio de resultados padronizados da SPEC.

O algoritmo escolhido foi a **busca linear** (`algoritmo2` da Lista 5). Ele foi implementado em C, Python e Java. Em todas as linguagens, o vetor de entrada foi preenchido com inteiros crescentes e o elemento procurado foi colocado na ultima posicao, forcando o pior caso da busca linear.

## 2. Parte I - Medicao de tempo

### 2.1 Funcoes e mecanismos pesquisados

| Recurso | O que mede | Resolucao tipica | Pontos positivos | Pontos negativos | Uso mais indicado |
|---|---|---|---|---|---|
| `clock()` | Tempo de CPU consumido pelo processo | Dependente de `CLOCKS_PER_SEC` | Simples; util para medir CPU efetivamente usada | Nao mede diretamente o tempo real percebido pelo usuario; pode enganar em programas que esperam I/O ou escalonamento | Medir consumo de CPU do processo |
| `time()` | Tempo civil desde a Epoch | Segundos | Interface minima e portavel | Resolucao muito baixa para benchmarks curtos | Marcas de tempo gerais, nao microbenchmarks |
| `gettimeofday()` | Tempo de parede | Microssegundos | Melhor granularidade que `time()` | Pode sofrer com ajuste de relogio do sistema; obsoleta para varios usos de benchmark | Medicoes simples legadas |
| `clock_gettime()` | Tempo de parede ou de CPU, dependendo do clock usado | Nano/microsegundos, dependendo do sistema | Flexivel; com `CLOCK_MONOTONIC` evita problemas de ajuste do relogio civil | Exige escolher corretamente o relogio | Benchmark de tempo decorrido com boa precisao |
| `perf` | Contadores de hardware e software | Nao e uma funcao de tempo; coleta eventos do processador | Permite enxergar instrucoes, ciclos, misses e desvios | Exige Linux e suporte do kernel; interpretacao mais tecnica | Analise arquitetural e investigacao de gargalos |

### 2.2 Funcao usada em cada linguagem

Para manter equivalencia metodologica, foi usado um relogio monotonic ou equivalente em cada implementacao:

- C: `clock_gettime(CLOCK_MONOTONIC, ...)`
- Python: `time.perf_counter_ns()`
- Java: `System.nanoTime()`

Essas tres escolhas medem tempo decorrido com alta granularidade e sao apropriadas para benchmark curto.

### 2.3 Metodologia experimental

- Tamanhos de entrada testados: `100`, `1000` e `10000`
- Repeticoes por tamanho e por linguagem: `10`
- Estatisticas calculadas: media, desvio padrao, minimo e maximo
- Criterio de busca: elemento sempre na ultima posicao do vetor

### 2.4 Cenario experimental adotado

Foi adotado o **Cenario B**, isto e, o mesmo computador fisico com diferentes ambientes de execucao:

- C nativo em Windows com executavel previamente gerado (`programa_c_static.exe`)
- Python em Windows com CPython 3.12.10
- Java em Windows com JVM HotSpot 1.8.0_481
- Analise `perf` em Linux Ubuntu rodando via WSL2 no mesmo host fisico

Embora a comparacao principal da Parte I seja entre linguagens, o uso do mesmo hardware elimina a variacao causada por maquinas diferentes e concentra a comparacao nas tecnologias de compilacao/interpretacao e nas runtimes.

### 2.5 Ambiente de execucao

#### Host principal (Windows)

- Nome da maquina: `LUCASPC`
- Sistema operacional: `Microsoft Windows 11 Home`
- Versao: `10.0.26200`
- Placa-mae/modelo reportado pelo sistema: `B650M D3HP`
- Processador: `AMD Ryzen 7 9700X 8-Core Processor`
- Processadores logicos: `16`
- Memoria fisica total: `15.477 MB`
- Python: `3.12.10`
- Java runtime: `1.8.0_481`
- Java compiler: `javac 25.0.2`

#### Ambiente Linux usado na Parte II

- Distribuicao padrao no WSL: `Ubuntu`
- Kernel: `Linux 6.6.87.2-microsoft-standard-WSL2`
- GCC no WSL: `13.3.0`
- `perf`: `6.8.1`

### 2.6 Codigos utilizados

- [linear_search_benchmark.c](C:/Puc/Ac2/Lista6/c/linear_search_benchmark.c)
- [linear_search_benchmark.py](C:/Puc/Ac2/Lista6/python/linear_search_benchmark.py)
- [LinearSearchBenchmark.java](C:/Puc/Ac2/Lista6/java/LinearSearchBenchmark.java)

### 2.7 Tabelas de resultados

#### C

| Tamanho | Exec1 | Exec2 | Exec3 | Exec4 | Exec5 | Exec6 | Exec7 | Exec8 | Exec9 | Exec10 | Media (ms) | Desvio (ms) | Minimo (ms) | Maximo (ms) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 0.000100 | 0.000100 | 0.000100 | 0.000000 | 0.000000 | 0.000100 | 0.000000 | 0.000000 | 0.000000 | 0.000000 | 0.000040 | 0.000049 | 0.000000 | 0.000100 |
| 1000 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000200 | 0.000000 | 0.000200 | 0.000200 |
| 10000 | 0.001800 | 0.001900 | 0.001800 | 0.001800 | 0.001900 | 0.001800 | 0.001800 | 0.001900 | 0.001800 | 0.001900 | 0.001840 | 0.000049 | 0.001800 | 0.001900 |

#### Python

| Tamanho | Exec1 | Exec2 | Exec3 | Exec4 | Exec5 | Exec6 | Exec7 | Exec8 | Exec9 | Exec10 | Media (ms) | Desvio (ms) | Minimo (ms) | Maximo (ms) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 0.003100 | 0.002000 | 0.001500 | 0.001500 | 0.001400 | 0.001400 | 0.001400 | 0.001400 | 0.001300 | 0.001400 | 0.001640 | 0.000520 | 0.001300 | 0.003100 |
| 1000 | 0.016600 | 0.016500 | 0.016100 | 0.016100 | 0.016200 | 0.016100 | 0.016100 | 0.016200 | 0.016100 | 0.016000 | 0.016200 | 0.000184 | 0.016000 | 0.016600 |
| 10000 | 0.168500 | 0.190200 | 0.159700 | 0.157700 | 0.157800 | 0.157400 | 0.157500 | 0.160600 | 0.160600 | 0.160500 | 0.163050 | 0.009568 | 0.157400 | 0.190200 |

#### Java

| Tamanho | Exec1 | Exec2 | Exec3 | Exec4 | Exec5 | Exec6 | Exec7 | Exec8 | Exec9 | Exec10 | Media (ms) | Desvio (ms) | Minimo (ms) | Maximo (ms) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 100 | 0.001300 | 0.000700 | 0.000600 | 0.000600 | 0.000600 | 0.000600 | 0.000700 | 0.000600 | 0.000700 | 0.000600 | 0.000700 | 0.000205 | 0.000600 | 0.001300 |
| 1000 | 0.007800 | 0.007500 | 0.007500 | 0.007500 | 0.007400 | 0.007400 | 0.007400 | 0.007400 | 0.007400 | 0.007400 | 0.007470 | 0.000119 | 0.007400 | 0.007800 |
| 10000 | 0.076200 | 0.069200 | 0.058500 | 0.058300 | 0.063400 | 0.059400 | 0.053600 | 0.037200 | 0.017500 | 0.010700 | 0.050400 | 0.020591 | 0.010700 | 0.076200 |

### 2.8 Analise critica da Parte I

Os resultados mostram o crescimento esperado do tempo com o aumento da entrada, coerente com a complexidade linear do algoritmo. Em todas as instancias, a implementacao em C foi a mais rapida, seguida por Java e depois Python. Isso era esperado, pois C gera codigo nativo com baixissima sobrecarga de execucao, enquanto Python sofre mais com o custo do interpretador.

No Java, a instancia `10000` apresentou alta variacao entre as execucoes. Isso e compativel com o aquecimento da JVM e com o compilador JIT: as primeiras execucoes tendem a pagar um custo maior, enquanto as ultimas podem ficar significativamente mais rapidas depois das otimizacoes dinamicas.

Entre as funcoes estudadas, a mais indicada para comparacoes precisas de desempenho em nivel de sistema e `clock_gettime()` com `CLOCK_MONOTONIC`, porque ela mede tempo decorrido real, possui boa resolucao e nao sofre diretamente com ajustes do relogio civil. `time()` e inadequada para benchmarks curtos; `clock()` e util para tempo de CPU, mas nao para o tempo real percebido; `gettimeofday()` e melhor que `time()`, porem menos robusta para benchmark moderno; e `perf` complementa a analise ao mostrar o comportamento interno do hardware.

## 3. Parte II - Analise de desempenho arquitetural com perf

### 3.1 Preparacao

Para medir apenas a maior instancia, o programa em C foi ajustado para aceitar um tamanho opcional por linha de comando. Assim, a coleta com `perf` foi feita somente para `10000`, como pedido no enunciado.

Comando usado no WSL:

```bash
gcc -O2 -std=c11 -D_POSIX_C_SOURCE=199309L -o /tmp/programa_c_linux c/linear_search_benchmark.c -lm
/usr/lib/linux-tools-6.8.0-31/perf stat -e instructions,cycles,branches,branch-misses,cache-references,cache-misses /tmp/programa_c_linux 10000
```

### 3.2 Resultados do perf

| Instancia | Instrucoes | Ciclos | CPI | Branches | Branch Misses | Cache References | Cache Misses |
|---|---:|---:|---:|---:|---:|---:|---:|
| 10000 | 1978344 | 2140633 | 1.0820 | 486237 | 9792 | 124166 | 21027 |

Metricas derivadas:

- `IPC = instructions / cycles = 0.92`
- `CPI = cycles / instructions = 1.0820`
- `Taxa de branch miss = 9792 / 486237 = 2.01%`
- `Taxa de cache miss = 21027 / 124166 = 16.93%`

### 3.3 Discussao da Parte II

O CPI medido ficou em aproximadamente `1.08`, o que indica uma execucao relativamente eficiente para um algoritmo simples e fortemente sequencial. Nao e um CPI "perfeito", mas tambem nao revela um gargalo severo de pipeline ou um comportamento fortemente limitado por memoria.

A taxa de `branch misses` ficou em cerca de `2.01%`, valor moderado e coerente com um laco simples com comparacao repetitiva. Nao parece haver um problema grave de predicao de desvios neste programa.

Ja a taxa de `cache misses` ficou em `16.93%` sobre as referencias de cache contabilizadas pelo `perf`. Embora esse numero chame mais atencao do que os desvios, o algoritmo ainda manteve um CPI baixo, o que sugere que, para essa entrada e nesse ambiente, as faltas de cache nao foram suficientes para degradar fortemente a execucao. Em outras palavras, o programa continua leve e o acesso sequencial ao vetor ajuda o processador a manter um comportamento previsivel.

Como observacao metodologica, a coleta foi realizada em Linux sobre WSL2 no mesmo computador fisico. Isso atende ao uso da ferramenta `perf`, mas pode introduzir pequenas diferencas em relacao a uma instalacao Linux nativa.

## 4. Parte III - Comparacao com benchmarks padronizados da SPEC

### 4.1 Benchmarks escolhidos

Foram usados dois benchmarks inteiros oficialmente publicados pela SPEC CPU2017:

- `602.gcc_s`
- `605.mcf_s`

Eles sao adequados para a atividade porque representam, respectivamente, um compilador C e uma aplicacao de planejamento/otimizacao, ambos citados na familia de benchmarks discutida em aula.

### 4.2 Maquinas comparadas

- `M1`: Cisco UCS C220 M7 - Intel Xeon Silver 4514Y
- `M2`: Dell PowerEdge R740xd - Intel Xeon Gold 6258R
- `M3`: Dell PowerEdge R7625 - AMD EPYC 9274F

Para manter a comparacao em termos de **tempo de execucao**, foram extraidos os **tempos medianos em segundos** das tabelas oficiais da SPEC quando havia multiplas medicoes publicadas para o benchmark.

### 4.3 Tempos absolutos

| Maquina | 602.gcc_s (s) | 605.mcf_s (s) |
|---|---:|---:|
| M1 | 372 | 235 |
| M2 | 375 | 251 |
| M3 | 242 | 205 |

### 4.4 Tempos relativos em relacao a M1

Formula usada:

`tempo_relativo = tempo_maquina / tempo_M1`

| Maquina | 602.gcc_s | 605.mcf_s |
|---|---:|---:|
| M1 | 1.0000 | 1.0000 |
| M2 | 1.0081 | 1.0681 |
| M3 | 0.6505 | 0.8723 |

### 4.5 Media geometrica dos tempos relativos

| Maquina | Media geometrica |
|---|---:|
| M1 | 1.0000 |
| M2 | 1.0376 |
| M3 | 0.7533 |

### 4.6 Discussao da Parte III

A melhor maquina no conjunto dos dois benchmarks foi a `M3`, pois apresentou a menor media geometrica dos tempos relativos (`0.7533`). Isso significa que, no agregado, ela executou os benchmarks em menos tempo que a maquina de referencia `M1`.

A `M2` ficou levemente pior que a referencia, com media geometrica `1.0376`, indicando desempenho global um pouco mais lento no conjunto escolhido. Esse resultado tambem reforca a importancia de nao resumir comparacoes entre maquinas usando media aritmetica simples de tempos relativos; a media geometrica e a forma correta de agregar esse tipo de razao.

## 5. Conclusao

O trabalho mostrou, na pratica, que desempenho nao deve ser interpretado por uma unica metrica isolada. Na Parte I, os tempos confirmaram o impacto das linguagens e das runtimes, com C como opcao mais rapida, Java em posicao intermediaria e Python como alternativa mais lenta para esse algoritmo.

Na Parte II, o `perf` mostrou que o programa em C executa com CPI baixo e sem sinais de gargalo grave de predicao de desvios. Na Parte III, os resultados oficiais da SPEC permitiram comparar tres maquinas de maneira padronizada e mostraram vantagem da maquina baseada em AMD EPYC 9274F nos benchmarks selecionados.

## 6. Referencias usadas na Parte III

Resultados oficiais da SPEC consultados:

- Cisco UCS C220 M7 (Intel Xeon Silver 4514Y): https://www.spec.org/cpu2017/results/res2024q3/cpu2017-20240729-44301.html
- Dell PowerEdge R740xd (Intel Xeon Gold 6258R): https://www.spec.org/cpu2017/results/res2020q2/cpu2017-20200525-22534.html
- Dell PowerEdge R7625 (AMD EPYC 9274F): https://www.spec.org/cpu2017/results/res2024q1/cpu2017-20231218-40338.html

## 7. Anexo - Comandos executados

### Windows

```powershell
.\c\programa_c_static.exe
python .\python\linear_search_benchmark.py
java -cp .\java LinearSearchBenchmark
```

### Linux / WSL2

```bash
gcc -O2 -std=c11 -D_POSIX_C_SOURCE=199309L -o /tmp/programa_c_linux c/linear_search_benchmark.c -lm
/usr/lib/linux-tools-6.8.0-31/perf stat -e instructions,cycles,branches,branch-misses,cache-references,cache-misses /tmp/programa_c_linux 10000
```
