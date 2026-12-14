Tutorial de como rodar a modularizacao no vs code(ambiente onde o codigo funciodna devidamente):


Passo 1: Gerar o arquivo tasks.json
  
  -Abra o arquivo main.c no editor do VS Code.

  -Pressione Ctrl + Shift + P para abrir a Paleta de Comandos.

  -Digite Tasks: Configure Default Build Task (ou Tarefas: Configurar Tarefa de Compilação Padrão) e pressione Enter.

  -Selecione C/C++: gcc.exe build active file.

  -Verificação: Uma pasta .vscode aparece no Explorador de Arquivos e o arquivo tasks.json abre automaticamente no editor. 


Passo 2: Configurar o tasks.json para compilar todos os .c

  -No arquivo tasks.json, localize a lista "args" e substitua "${file}" pelos arquivos .c do projeto:

    "args": [
      "-fdiagnostics-color=always",
      "-g",
      "${fileDirname}\\main.c",
      "${fileDirname}\\Funcoes_auxiliares.c",
      "${fileDirname}\\Funcoes_principais.c",
      "-o",
      "${fileDirname}\\${fileBasenameNoExtension}.exe"
    ],

  -Verificação: Salve com Ctrl + S e confirme que não há sublinhados vermelhos de erro de sintaxe JSON (todas as linhas antes da última devem terminar com vírgula ,).


Passo 3: Compilar o projeto (Ctrl + Shift + B)
  
  -Clique na aba main.c para deixá-la ativa no editor.
  
  -Pressione Ctrl + Shift + B (não use o botão ▷ no canto superior direito, pois ele ignora o tasks.json).
  
  -Verificação: O terminal integrado exibe Build finished successfully e gera o executável main.exe na pasta do projeto.

  -Apos fazer tudo isso, execute o codigo usando Ctrl + F5.

