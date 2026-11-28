# RAM Stress — Teste Educacional de Consumo de Memória

Este projeto contém dois programas escritos em C para Windows que ocupam progressivamente a memória RAM de forma controlada por meio de pequenos blocos. O objetivo é **educacional** e voltado para uso em ambiente de laboratório, como estudo de gerenciamento de memória, monitoramento de recursos e comportamento do sistema sob pressão.

> [!WARNING]
> **Este programa pode consumir toda a memória disponível e tornar o sistema instável.** Use-o somente em laboratório, máquina virtual ou computador descartável. Não execute em produção, em um servidor crítico, em equipamento compartilhado ou em uma máquina com dados importantes sem uma suspensão adequada. O conteúdo deste repositório não deve ser usado para prejudicar sistemas ou interromper serviços.

## Conteúdo do projeto

- `ram_stress.c`: programa principal que inicia uma cópia de `stress.exe` e aloca memória em blocos de 16 MiB.
- `stress.c`: programa secundário que tenta iniciar outra cópia de si mesmo e também aloca memória em blocos de 16 MiB.
- `gerar_exe.txt`: instrução para Windows PowerShell que cria a pasta `Executaveis` e compila os dois programas.
- `Executaveis/`: pasta em que os arquivos executáveis são gerados.

## O que os programas fazem

### `ram_stress.exe`

1. Obtém o caminho completo do próprio executável com `GetModuleFileNameA`.
2. Remove o nome do arquivo do caminho para obter a pasta atual.
3. Constrói o caminho para `stress.exe`, que deve estar na mesma pasta.
4. Usa `CreateProcessA` para iniciar um processo filho `stress.exe`.
5. Entra em um loop infinito e, a cada iteração:
   - soma 16 MiB ao total já alocado;
   - chama `realloc` para aumentar o bloco mantido pelo processo;
   - chama `memset` para preencher o novo bloco com o byte `0xA5`;
   - informa no console quantos MiB foram alocados.

Se a alocação falhar, o programa tenta continuar em vez de terminar imediatamente. Essa falha pode ocorrer por falta de memória, limitações de memória virtual ou políticas do Windows.

### `stress.exe`

O arquivo compilado a partir de `stress.c` possui duas funções principais:

1. Tenta iniciar outra cópia de `stress.exe` na mesma pasta, por meio de `CreateProcessA`.
2. Executa o mesmo loop infinito de alocação de 16 MiB usado por `ram_stress.exe`.

Como o programa inicia uma cópia de si mesmo, cada processo pode criar outro processo antes de começar a consumir memória. Consequentemente, o número de processos pode crescer ao longo do tempo. O processo pai e seus descendentes mantêm seus próprios blocos de memória. Encerrar apenas o processo original pode não encerrar os processos filhos já criados.

## Como funciona a alocação

Os programas usam `realloc` para aumentar um único bloco continuamente:

- O bloco inicial é `NULL`, ou seja, não representa memória alocada.
- Cada ciclo adiciona aproximadamente 16 MiB.
- `memset` escreve em toda a nova área, obrigando o sistema a materializar o consumo em vez de reservar apenas um espaço virtual.
- O processo repete o ciclo até ocorrer uma falha ou até que seja encerrado manualmente.

No Windows, a memória disponível a cada processo pode depender de:

- Arquitetura do executável;
- Limite de memória virtual;
- Memória física disponível;
- Arquivo de paginação;
- Configuração da máquina virtual;
- Política do sistema operacional;
- Uso atual de outros aplicativos.

MiB neste projeto representa $1024 \times 1024$ bytes. Portanto, um bloco declarado como 16 MiB possui 16.777.216 bytes.

## Como compilar

### Pré-requisitos

A compilação requer um compilador **GCC para Windows** instalado no computador, como uma distribuição baseada em MinGW-w64. Além disso, o executável `gcc` precisa estar configurado no `PATH` do Windows para que o terminal consiga encontrá-lo.

O arquivo `gerar_exe.txt` contém um comando preparado especificamente para ser executado no **Windows PowerShell**. Não use CMD, Prompt de Comando ou outro terminal para executar o arquivo como se fosse um script; copie o comando mostrado abaixo no PowerShell ou abra o arquivo no editor para copiar seu conteúdo.

Você pode confirmar que o GCC está disponível abrindo o PowerShell e executando:

```powershell
gcc --version
```

Se o PowerShell informar que `gcc` não foi reconhecido como comando, instale ou configure o GCC/MinGW-w64 e reinicie o terminal antes de continuar.

### Usando o arquivo `gerar_exe.txt`

Abra o **PowerShell** na pasta raiz do projeto. Por exemplo:

```powershell
cd "C:\caminho\para\RAMStress"
```

Depois, execute exatamente este comando, que também está registrado em `gerar_exe.txt`:

```powershell
New-Item -ItemType Directory -Force -Path .\Executaveis | Out-Null; gcc .\stress.c -o .\Executaveis\stress.exe; gcc .\ram_stress.c -o .\Executaveis\ram_stress.exe
```

As três partes desse comando fazem o seguinte:

1. `New-Item -ItemType Directory -Force -Path .\Executaveis | Out-Null` cria a pasta `Executaveis` caso ela ainda não exista.
2. `gcc .\stress.c -o .\Executaveis\stress.exe` compila `stress.c` e gera `Executaveis\stress.exe`.
3. `gcc .\ram_stress.c -o .\Executaveis\ram_stress.exe` compila `ram_stress.c` e gera `Executaveis\ram_stress.exe`.

Quando a compilação terminar sem mensagens de erro, os dois executáveis estarão em:

```text
Executaveis\stress.exe
Executaveis\ram_stress.exe
```

Também é possível executar os três passos separadamente no PowerShell:

```powershell
New-Item -ItemType Directory -Force -Path .\Executaveis | Out-Null
gcc .\stress.c -o .\Executaveis\stress.exe
gcc .\ram_stress.c -o .\Executaveis\ram_stress.exe
```

É obrigatório manter `ram_stress.exe` e `stress.exe` na mesma pasta, pois o programa localiza o segundo executável usando o diretório em que foi iniciado.

## Como executar com segurança

1. Use uma máquina virtual ou laboratório isolado.
2. Faça uma cópia de segurança dos dados importantes.
3. Feche aplicativos e serviços não necessários.
4. Configure limites de memória para a máquina virtual, se possível.
5. Abra o Gerenciador de Tarefas ou outra ferramenta de monitoramento.
6. Execute `ram_stress.exe` pelo terminal:

```powershell
.\Executaveis\ram_stress.exe
```

7. Observe o consumo no Gerenciador de Tarefas.
8. Pare o teste assim que atingir o limite planejado.

O console exibirá mensagens semelhantes a:

```text
Iniciando processos a partir de: C:\pasta\Executaveis\stress.exe
Processo filho 0 iniciado.
Memoria alocada e inicializada: 16 MiB
Memoria alocada e inicializada: 32 MiB
```

## Como interromper o teste

A maneira mais simples de interromper o programa é fechar o console com `Ctrl+C`. Como a implementação cria processos filhos, também pode ser necessário encerrá-los manualmente no Gerenciador de Tarefas.

Em uma máquina virtual, uma opção mais segura é usar um snapshot já preparado e restaurar a máquina após o teste. Não confie somente em `Ctrl+C` caso vários processos tenham sido criados.

No PowerShell, os processos podem ser encontrados e encerrados pelo nome do executável:

```powershell
Get-Process ram_stress, stress -ErrorAction SilentlyContinue |
    Stop-Process -Force
```

> Use esse comando apenas no ambiente de laboratório destinado ao teste. Ele encerra todos os processos chamados `ram_stress` ou `stress` existentes naquele sistema.

## Monitoramento recomendado

Durante o experimento, acompanhe:

- Memória em uso;
- Memória disponível;
- Memória em cache;
- Memória virtual/paginada;
- Número de processos;
- Uso de CPU;
- Uso de disco relacionado à paginação;
- Eventuais erros do sistema operacional.

Também é recomendável registrar o tempo para cada quantidade de memória consumida. Isso permite comparar o desempenho da máquina antes e depois de pressionar seus limites.

## Possíveis efeitos

Dependendo da máquina e da carga atual, o teste pode causar:

- Lentidão geral;
- Travamento de aplicativos;
- Aumento do uso de paginação;
- Uso elevado de disco;
- Rejeição de novas alocações;
- Finalização automática de processos pelo sistema;
- Erro de falta de memória;
- Instabilidade temporária;
- Travamento da máquina virtual ou do Windows.

## Comportamento esperado em caso de falta de memória

Quando `realloc` falhar, o código registra uma mensagem como:

```text
Alocacao falhou apos 2048 MiB.
```

Nesse caso, o ponteiro existente é preservado porque o resultado NULL não é atribuído diretamente ao ponteiro original. O loop continua tentando alocar o mesmo tamanho seguinte. Esse comportamento pode gerar mensagens repetidas até que o processo seja encerrado.

## Observações técnicas sobre o código

### Uso de `realloc`

A expressão usada é:

```c
aux = (unsigned char *)realloc(v, nextBytes);
```

O resultado é armazenado em `aux` antes de atualizar `v`. Isso evita perda do ponteiro atual caso `realloc` retorne `NULL`.

### Finalização dos processos filhos

Os identificadores de processo e thread são fechados após `CreateProcessA`, mas os processos continuam existindo. Fechar um handle não termina o processo correspondente.

### Caminho dos executáveis

O programa usa `GetModuleFileNameA` e assume que `stress.exe` está na mesma pasta do executável atual. Ele usa barras invertidas de Windows e não procura o arquivo em outras pastas ou no `PATH`.

### Observação sobre o tempo em `stress.c`

A linha `Sleep(0.2);` envia o valor inteiro `0` para `Sleep`, pois `Sleep` recebe milissegundos. Por isso, ela não produz uma pausa de 200 milissegundos e seu efeito prático é semelhante a `Sleep(0)`. Mesmo assim, o loop continua criando processos e alocando memória sem uma espera significativa.

### Multiplicação de processos

Se a intenção fosse executar apenas um processo secundário por instância, seria necessário evitar que `stress.exe` inicie outra cópia de si mesmo. Como o projeto atual não possui esse controle, não espere um único processo: cada execução de `stress.exe` pode originar outros processos.

## Recomendações para uso em laboratório

- Execute primeiro em uma máquina virtual com poucos recursos.
- Defina um limite máximo na configuração da VM.
- Habilite snapshots antes do teste.
- Adicione monitoramento de processos e memória.
- Estabeleça o critério de parada antes de iniciar.
- Interrompa o teste ao atingir o consumo planejado.
- Documente a versão do sistema, arquitetura da CPU, quantidade de RAM e configuração da paginação.
- Não execute fora de um ambiente autorizado ou controlado.

## Uso legítimo

Este projeto foi criado para fins **educacionais e de teste em laboratório**. Exemplos apropriados incluem:

- Aprender como funções de alocação da biblioteca C se comportam;
- Demonstrar pressão de memória em uma máquina virtual;
- Testar alertas de monitoramento;
- Estudar paginação e memória virtual;
- Avaliar o impacto de processos com alto consumo de memória;
- Ensaiar procedimentos de recuperação e encerramento.

## Licença

Considere adicionar uma licença ao projeto antes de publicá-lo. Isso ajuda a definir claramente como o código pode ser usado, distribuído ou modificado.
