// Sistema de gerenciamento de livros.
// O programa permite cadastrar, listar, pesquisar e ordenar livros,
// além de salvar e carregar o acervo.

#include <stdio.h>
#include <stdbool.h>
#include <windows.h>
#include <string.h>

#define TAMANHO_ACERVO 20

// Estrutura que representa um livro no acervo.
// Cada campo guarda uma informação relevante.
struct Livro
{
    int codigo;
    char titulo[50];
    char autor[30];
    char area[30];
    int ano;
    char editora[30];
};

// Cabeçalhos de funções utilizadas no programa.
void ordenarLivros(struct Livro acervo[], int tamanho);
void imprimirLivros(struct Livro acervo[], int tamanho);
void pesquisarLivro(struct Livro acervo[], int tamanho);
void cadastrarLivros(struct Livro acervo[], int tamanho);

void lerAcervo(struct Livro acervo[], int tamanho);
void salvarAcervo(struct Livro acervo[], int tamanho);
int lerInteiro(const char *msg, int min);
bool contemNumero(int vetor[], int tamanho, int valor);
int lerOpcaoEscolhida(int valorMinimo, int valorMaximo);
void lerTexto(const char *msg, char *destino, int tamanho);
bool acervoPossuiLivros(struct Livro acervo[], int tamanho);
bool confirmarCadastroLivros(struct Livro acervo[], int tamanho);
int quantidadeLivrosCadastrados(struct Livro acervo[], int tamanho);

// Função principal.
// Configura o console para UTF-8, carrega o acervo do arquivo
// e exibe o menu principal dentro de um laço.
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    struct Livro acervo[TAMANHO_ACERVO] = {0};
    lerAcervo(acervo, TAMANHO_ACERVO);

    bool sairDoSistema = false;

    printf("------------------------------\nBem-vindo ao sistema de gerenciamento de livros!\n------------------------------\n");

    // Laço principal do menu.
    while (!sairDoSistema)
    {
        printf("Escolha uma opção:\n------------------------------\n");
        printf("1 - Cadastrar livros\n");
        printf("2 - Imprimir todos os livros\n");
        printf("3 - Pesquisar livro por código\n");
        printf("4 - Ordenar livros por ano de publicação\n");
        printf("5 - Sair do programa\n------------------------------\n");

        int opcaoEscolhida = lerOpcaoEscolhida(1, 5);
        printf("------------------------------\n");

        // Estrutura de seleção que chama cada funcionalidade.
        switch (opcaoEscolhida)
        {
        case 1:
            cadastrarLivros(acervo, TAMANHO_ACERVO);
            break;
        case 2:
            imprimirLivros(acervo, TAMANHO_ACERVO);
            break;
        case 3:
            pesquisarLivro(acervo, TAMANHO_ACERVO);
            break;
        case 4:
            ordenarLivros(acervo, TAMANHO_ACERVO);
            break;
        case 5:
            printf("Saindo do sistema. Até logo!\n");
            printf("------------------------------\n");
            sairDoSistema = true;
            break;
        }
    }

    system("pause");
    return 0;
}

// Função de cadastro.
// Percorre o vetor de livros e solicita os dados do usuário.
// Garante que o código seja único, usando um vetor auxiliar.
void cadastrarLivros(struct Livro acervo[], int tamanho)
{
    bool podeCadastrar = confirmarCadastroLivros(acervo, tamanho);

    if (!podeCadastrar)
    {
        return;
    }

    int codigosJaUsados[TAMANHO_ACERVO] = {0};

    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo == 0)
            continue;
        codigosJaUsados[i] = acervo[i].codigo;
    }

    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo != 0)
            continue;

        bool codigoValido = false;
        printf("Cadastro do livro %d:\n", i + 1);

        // Loop para validar código único.
        while (!codigoValido)
        {
            acervo[i].codigo = lerInteiro("Código: ", 1);

            if (!contemNumero(codigosJaUsados, tamanho, acervo[i].codigo))
            {
                codigosJaUsados[i] = acervo[i].codigo;
                codigoValido = true;
            }
            else
            {
                printf("Código já utilizado. Por favor, insira um código único.\n");
            }
        }

        // Leitura dos demais campos do livro.
        lerTexto("Título: ", acervo[i].titulo, 50);
        lerTexto("Autor: ", acervo[i].autor, 30);
        lerTexto("Área: ", acervo[i].area, 30);
        acervo[i].ano = lerInteiro("Ano de publicação: ", 0);
        lerTexto("Editora: ", acervo[i].editora, 30);
        printf("------------------------------\n");

        bool entradaValida = false;
        char resposta;

        while (!entradaValida)
        {
            printf("Deseja cadastrar mais algum livro? (s/n): ");
            scanf(" %c", &resposta);
            fflush(stdin);

            if (resposta == 's' || resposta == 'S' || resposta == 'n' || resposta == 'N')
            {
                entradaValida = true;
            }
            else
            {
                printf("Entrada inválida. Por favor, responda com 's' ou 'n'.\n");
            }
        }

        printf("------------------------------\n");

        if (resposta == 's' || resposta == 'S')
        {
            continue;
        }
        else
        {
            break;
        }
    }

    // Salva o acervo no arquivo após cadastrar.
    salvarAcervo(acervo, tamanho);
}

// Verifica se um valor inteiro já aparece no vetor.
// Usado para garantir códigos de livros únicos.
bool contemNumero(int vetor[], int tamanho, int valor)
{
    for (int i = 0; i < tamanho; i++)
    {
        if (vetor[i] == valor)
        {
            return true;
        }
    }
    return false;
}

// Exibe todos os livros cadastrados no acervo.
// Ignora posições vazias (código == 0).
void imprimirLivros(struct Livro acervo[], int tamanho)
{
    if (!acervoPossuiLivros(acervo, tamanho))
    {
        printf("Nenhum livro cadastrado no acervo.\n------------------------------\n");
        return;
    }

    printf("Acervo de Livros:\n------------------------------\n");

    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo == 0)
            continue;

        printf("Livro %d:\n", i + 1);
        printf("Código: %d\n", acervo[i].codigo);
        printf("Título: %s\n", acervo[i].titulo);
        printf("Autor: %s\n", acervo[i].autor);
        printf("Área: %s\n", acervo[i].area);
        printf("Ano de publicação: %d\n", acervo[i].ano);
        printf("Editora: %s\n", acervo[i].editora);
        printf("------------------------------\n");
    }
}

// Verifica se o acervo possui pelo menos um livro cadastrado.
bool acervoPossuiLivros(struct Livro acervo[], int tamanho)
{
    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo != 0)
        {
            return true;
        }
    }
    return false;
}

// Pesquisa um livro pelo código digitado pelo usuário.
// Percorre o vetor até encontrar um código correspondente.
void pesquisarLivro(struct Livro acervo[], int tamanho)
{
    if (!acervoPossuiLivros(acervo, tamanho))
    {
        printf("Nenhum livro cadastrado no acervo.\n------------------------------\n");
        return;
    }

    int codigoBusca = lerInteiro("Digite o código do livro a ser pesquisado: ", 1);
    printf("------------------------------\n");

    int i = 0;
    while (i < tamanho)
    {
        if (acervo[i].codigo == 0)
        {
            i++;
            continue;
        }

        if (acervo[i].codigo == codigoBusca)
        {
            printf("Livro encontrado:\n");
            printf("- Código: %d\n", acervo[i].codigo);
            printf("- Título: %s\n", acervo[i].titulo);
            printf("- Autor: %s\n", acervo[i].autor);
            printf("- Área: %s\n", acervo[i].area);
            printf("- Ano de publicação: %d\n", acervo[i].ano);
            printf("- Editora: %s\n", acervo[i].editora);
            printf("------------------------------\n");
            return;
        }
        i++;
    }
    printf("Livro com código %d não encontrado.\n", codigoBusca);
    printf("------------------------------\n");
}

// Ordena o acervo usando o método Bubble Sort,
// comparando os anos de publicação.
void ordenarLivros(struct Livro acervo[], int tamanho)
{
    // Se não há nenhum livro, não tem o que ordenar.
    if (!acervoPossuiLivros(acervo, tamanho))
    {
        printf("Nenhum livro cadastrado no acervo.\n------------------------------\n");
        return;
    }

    // Criamos um vetor temporário que receberá primeiro todos os livros válidos
    // (codigo != 0), preservando a ordem atual, e depois preenchemos o resto com
    // structs vazios. Isso garante que o BubbleSort não precise lidar com "buracos".
    struct Livro temp[TAMANHO_ACERVO];
    int idx = 0;

    // Copia apenas os livros preenchidos.
    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo != 0)
        {
            temp[idx++] = acervo[i];
        }
    }

    // Preenche o resto com livros vazios.
    while (idx < tamanho)
    {
        temp[idx++] = (struct Livro){0};
    }

    // Copia de volta para o acervo original.
    for (int i = 0; i < tamanho; i++)
    {
        acervo[i] = temp[i];
    }

    int qtd = quantidadeLivrosCadastrados(acervo, tamanho);

    // Bubble Sort clássico, mas funcionando apenas até "qtd",
    // ignorando completamente os vazios que já estão no final.
    for (int i = 0; i < qtd - 1; i++)
    {
        for (int j = 0; j < qtd - i - 1; j++)
        {
            if (acervo[j].ano > acervo[j + 1].ano)
            {
                struct Livro t = acervo[j];
                acervo[j] = acervo[j + 1];
                acervo[j + 1] = t;
            }
        }
    }

    // Salva o acervo ordenado no arquivo.
    salvarAcervo(acervo, tamanho);
    printf("Livros ordenados por ano de publicação com sucesso.\n------------------------------\n");
}

// Lê uma string do usuário, evitando buffer sujo e entrada vazia.
// Usa fgets e trata o '\n' corretamente.
void lerTexto(const char *msg, char *destino, int tamanho)
{
    bool entradaValida = false;

    while (!entradaValida)
    {
        printf("%s", msg);

        // fgets retorna NULL apenas em erro ou EOF.
        if (fgets(destino, tamanho, stdin) == NULL)
        {
            return;
        }

        int len = strlen(destino);

        // Remove o '\n' caso ele tenha vindo da entrada.
        if (len > 0 && destino[len - 1] == '\n')
        {
            destino[len - 1] = '\0';
        }
        else
        {
            // Caso não tenha vindo '\n', o buffer ainda tem lixo.
            fflush(stdin);
        }

        if (strlen(destino) == 0)
        {
            printf("Entrada inválida. O texto não pode ser vazio.\n");
        }
        else
        {
            entradaValida = true;
        }
    }
}

// Lê um número inteiro do usuário garantindo validade e limite mínimo.
int lerInteiro(const char *msg, int min)
{
    int inteiro;
    bool entradaValida = false;

    while (!entradaValida)
    {
        printf("%s", msg);

        // scanf retorna 1 se conseguiu ler um número.
        if (scanf("%d", &inteiro) != 1)
        {
            fflush(stdin);
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        else if (inteiro < min)
        {
            fflush(stdin);
            printf("Entrada inválida. Digite um número maior ou igual a %d.\n", min);
            continue;
        }
        else
        {
            fflush(stdin);
            entradaValida = true;
        }
    }

    return inteiro;
}

// Lê a opção do menu garantindo que esteja dentro do intervalo permitido.
int lerOpcaoEscolhida(int valorMinimo, int valorMaximo)
{
    int opcaoEscolhida;
    bool entradaValida = false;

    while (!entradaValida)
    {
        printf("Opção escolhida: ");

        if (scanf("%d", &opcaoEscolhida) != 1)
        {
            fflush(stdin);
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        else if (opcaoEscolhida < valorMinimo || opcaoEscolhida > valorMaximo)
        {
            fflush(stdin);
            printf("Opção inválida. Escolha um número entre %d e %d.\n", valorMinimo, valorMaximo);
            continue;
        }
        else
        {
            fflush(stdin);
            entradaValida = true;
        }
    }

    return opcaoEscolhida;
}

// Salva o acervo completo em um arquivo binário (acervo.dat).
// Usa fwrite para gravar o vetor inteiro de structs.
void salvarAcervo(struct Livro acervo[], int tamanho)
{
    FILE *arquivo = fopen("acervo.dat", "wb");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo para salvar o acervo.\n");
        return;
    }

    fwrite(acervo, sizeof(struct Livro), tamanho, arquivo);
    fclose(arquivo);
    printf("Acervo salvo com sucesso.\n");
    printf("------------------------------\n");
}

// Lê o arquivo binário acervo.dat, se existir,
// e carrega os dados para o vetor de livros.
void lerAcervo(struct Livro acervo[], int tamanho)
{
    FILE *arquivo = fopen("acervo.dat", "rb");
    if (arquivo == NULL)
    {
        printf("------------------------------\n");
        printf("Nenhum arquivo de acervo encontrado. Iniciando com acervo vazio.\n");
        return;
    }

    fread(acervo, sizeof(struct Livro), tamanho, arquivo);
    fclose(arquivo);
    printf("------------------------------\n");
    printf("Acervo carregado com sucesso.\n");
}

// Confirmação para sobrescrever o acervo existente.
// Se o primeiro livro tiver código diferente de zero,
// significa que há livros cadastrados.
bool confirmarCadastroLivros(struct Livro acervo[], int tamanho)
{
    if (acervo[0].codigo != 0)
    {
        printf("O acervo já contém %d livros cadastrados.\n", quantidadeLivrosCadastrados(acervo, tamanho));

        bool entradaValida = false;
        char resposta;

        if (quantidadeLivrosCadastrados(acervo, tamanho) >= tamanho)
        {
            printf("O acervo está cheio. Para cadastrar novos livros, é necessário sobrescrever o acervo existente.\n");

            while (!entradaValida)
            {
                printf("Deseja sobrescrever o acervo existente? (s/n): ");
                scanf(" %c", &resposta);
                fflush(stdin);

                if (resposta == 's' || resposta == 'S' || resposta == 'n' || resposta == 'N')
                {
                    entradaValida = true;
                }
                else
                {
                    printf("Entrada inválida. Por favor, responda com 's' ou 'n'.\n");
                }
            }

            if (resposta == 's' || resposta == 'S')
            {
                for (int i = 0; i < tamanho; i++)
                {
                    acervo[i] = (struct Livro){0};
                }

                printf("Acervo existente será sobrescrito.\n");
                printf("------------------------------\n");
                return true;
            }
            else
            {
                printf("Cadastro cancelado. O acervo existente foi mantido.\n");
                printf("------------------------------\n");
                return false;
            }
        }
        else
        {
            while (!entradaValida)
            {
                printf("Deseja continuar e adicionar novos livros? (s/n): ");
                scanf(" %c", &resposta);
                fflush(stdin);

                if (resposta == 's' || resposta == 'S' || resposta == 'n' || resposta == 'N')
                {
                    entradaValida = true;
                }
                else
                {
                    printf("Entrada inválida. Por favor, responda com 's' ou 'n'.\n");
                }
            }

            if (resposta == 's' || resposta == 'S')
            {
                printf("Continuando com o cadastro de novos livros.\n");
                printf("------------------------------\n");
                return true;
            }
            else
            {
                printf("Cadastro cancelado. O acervo existente foi mantido.\n");
                printf("------------------------------\n");
                return false;
            }
        }
    }

    return true;
}

int quantidadeLivrosCadastrados(struct Livro acervo[], int tamanho)
{
    int quantidade = 0;
    for (int i = 0; i < tamanho; i++)
    {
        if (acervo[i].codigo != 0)
        {
            quantidade++;
        }
    }
    return quantidade;
}