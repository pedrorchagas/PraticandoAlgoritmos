#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 30

/**
 * Representa um aluno com sua matrícula, nome, notas e média final.
 * @typedef {struct} aluno
 * @property {int} matricula - Matrícula do aluno (usada como chave no hash).
 * @property {char[]} nome - Nome do aluno (até TAM_NOME - 1 caracteres).
 * @property {float} N1 - Primeira nota.
 * @property {float} N2 - Segunda nota.
 * @property {float} N3 - Terceira nota.
 * @property {float} N4 - Quarta nota.
 * @property {float} MF - Média final.
 */
struct aluno {
    int matricula;
    char nome[TAM_NOME];
    float N1, N2, N3, N4, MF;
};

/**
 * Tabela hash que armazena ponteiros para alunos.
 * @typedef {struct} Hash
 * @property {int} qtd - Quantidade de posições ocupadas.
 * @property {int} TABLE_SIZE - Quantidade total de posições da tabela.
 * @property {struct aluno**} itens - Vetor de ponteiros para os alunos (NULL = posição livre).
 */
struct hash {
    int qtd, TABLE_SIZE;
    struct aluno **itens;
};
typedef struct hash Hash;

Hash* criaHash (int tamanho);
void liberaHash (Hash* ha);
int valorString (char *str);
int insereHash_SemColisao (Hash* ha, struct aluno al);
int buscaHash_Semcolisao (Hash* ha, int mat, struct aluno* al);
int insereHash_EnderAberto (Hash* ha, struct aluno al);
int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al);

struct aluno criarAluno(int matricula, char* nome, float N1, float N2, float N3, float N4, float MF);
void inserirAlunosEmLote(Hash* hash);

/**
 * Imprime o tamanho da tabela e quantas posições estão ocupadas e livres.
 * @param {Hash*} ha - Tabela hash a ser analisada.
 * @param {char*} prefixo - Texto exibido no início da linha (ex.: "Tabela hash CRIADA").
 * @returns {void}
 */
void imprimeOcupacao (Hash* ha, char* prefixo)
{
    printf("%s com %d posições: %d ocupada(s) e %d livre(s).\n",
           prefixo, ha->TABLE_SIZE, ha->qtd, ha->TABLE_SIZE - ha->qtd);
}

/**
 * Atribui as quatro notas a um aluno da tabela e calcula sua média final.
 * Se a matrícula não for encontrada, nada é alterado.
 * @param {Hash*} ha - Tabela hash onde o aluno está armazenado.
 * @param {int} mat - Matrícula do aluno.
 * @param {float} N1 - Primeira nota.
 * @param {float} N2 - Segunda nota.
 * @param {float} N3 - Terceira nota.
 * @param {float} N4 - Quarta nota.
 * @returns {void}
 */
void atribuirNotas (Hash* ha, int mat, float N1, float N2, float N3, float N4)
{
    struct aluno al;
    int pos = buscaHash_Semcolisao(ha, mat, &al);
    if (pos > -1) {
        al.N1 = N1;
        al.N2 = N2;
        al.N3 = N3;
        al.N4 = N4;
        al.MF = (N1 + N2 + N3 + N4) / 4;
        *(ha->itens[pos]) = al;   // grava de volta na tabela
    }
}

/**
 * Busca um aluno pela matrícula e imprime sua posição, notas e média final,
 * ou uma mensagem informando que a matrícula não foi encontrada.
 * @param {Hash*} ha - Tabela hash onde a busca será feita.
 * @param {int} mat - Matrícula a ser consultada.
 * @returns {void}
 */
void consultarNotas (Hash* ha, int mat)
{
    struct aluno al;
    int pos = buscaHash_Semcolisao(ha, mat, &al);
    if (pos > -1) {
        printf("\nMatrícula %d na posição %d.\n", mat, pos);
        printf("Notas: %.1f, %.1f, %.1f, %.1f e MF: %.1f\n",
               al.N1, al.N2, al.N3, al.N4, al.MF);
    } else {
        printf("\nMatrícula %d não encontrada na tabela hash.\n", mat);
    }
}

/**
 * Ponto de entrada do programa: cria a tabela hash, insere 25 alunos,
 * atribui notas, consulta matrículas e libera a memória.
 * @returns {int} 0 em caso de sucesso; 1 se a tabela não puder ser criada.
 */
int main()
{
    int TAM_TABELA = 31;

    //a) Criar uma tabela hash com 31 posições - use a função criaHash()
    Hash* tabelaHash = criaHash(TAM_TABELA);
    if (tabelaHash == NULL) {
        printf("Erro ao criar a tabela hash.\n");
        return 1;
    }

    //b) Após a criação, imprima a quantidade de posições livres e ocupadas da tabela hash.
    imprimeOcupacao(tabelaHash, "Tabela hash CRIADA");

    //c) Inserir 25 alunos na tabela hash criada na alternativa a)
    //   Use as matriculas sequenciais começando com 2300, 2301,... até 2325 como chave.
    //   Use a função insereHash_SemColisao. Coloque valor zero nas notas e média.
    printf("\nInserindo 25 alunos na tabela hash...\n");
    inserirAlunosEmLote(tabelaHash);

    //d) Após a inserção, imprima a quantidade de posições livres e ocupadas da tabela hash.
    imprimeOcupacao(tabelaHash, "Tabela hash");

    //e) Atribua as notas para o aluno de matrícula 2305 e 2301 usando a tabela hash.
    //   Matricula 2305 - N1 = 6, N2 = 9, N3 = 5 e N4 = 8.
    //   Matricula 2301 - N1 = 9, N2 = 8, N3 = 9.5 e N4 = 10.
    printf("\nAtribuindo as notas e calculando a média...\n");
    atribuirNotas(tabelaHash, 2305, 6, 9, 5, 8);
    atribuirNotas(tabelaHash, 2301, 9, 8, 9.5, 10);

    // f) Busque as notas das matrícula 2301, 2302, 2305 e 2351.
    printf("\nConsultando as notas...\n");
    consultarNotas(tabelaHash, 2301);
    consultarNotas(tabelaHash, 2302);
    consultarNotas(tabelaHash, 2305);
    consultarNotas(tabelaHash, 2351);

    // g) Desaloque a memória alocada para a tabela hash.
    liberaHash(tabelaHash);

    return 0;
}

/**
 * Insere 25 alunos na tabela hash com matrículas sequenciais de 2300 a 2324
 * e todas as notas e a média zeradas.
 * @param {Hash*} hash - Tabela hash que receberá os alunos.
 * @returns {void}
 */
void inserirAlunosEmLote(Hash* hash) {
    int qntAlunos = 25;
    char NomesAlunos[][TAM_NOME] = {
        "Pedro Chagas",
        "Ana Beatriz Souza",
        "Lucas Oliveira",
        "Mariana Costa",
        "Gabriel Santos",
        "Juliana Ferreira",
        "Rafael Almeida",
        "Camila Rodrigues",
        "Thiago Pereira",
        "Larissa Martins",
        "Bruno Carvalho",
        "Fernanda Lima",
        "Matheus Ribeiro",
        "Isabela Gomes",
        "Gustavo Barbosa",
        "Leticia Araujo",
        "Felipe Cardoso",
        "Beatriz Mendes",
        "Vinicius Rocha",
        "Amanda Nascimento",
        "Diego Teixeira",
        "Carolina Moreira",
        "Leonardo Dias",
        "Natalia Castro",
        "Eduardo Freitas"
    };

    for (int i = 0; i < qntAlunos; i++) {
        insereHash_SemColisao(hash, criarAluno(2300 + i, NomesAlunos[i], 0, 0, 0, 0, 0));
    }
}

/**
 * Cria e preenche uma struct aluno com os dados informados.
 * @param {int} matricula - Matrícula do aluno.
 * @param {char*} nome - Nome do aluno (deve caber em TAM_NOME, incluindo o '\0').
 * @param {float} N1 - Primeira nota.
 * @param {float} N2 - Segunda nota.
 * @param {float} N3 - Terceira nota.
 * @param {float} N4 - Quarta nota.
 * @param {float} MF - Média final.
 * @returns {struct aluno} Aluno preenchido (retornado por valor).
 */
struct aluno criarAluno(int matricula, char* nome, float N1, float N2, float N3, float N4, float MF) {
    struct aluno novoAluno;
    novoAluno.matricula = matricula;
    strcpy(novoAluno.nome, nome);
    novoAluno.N1 = N1;
    novoAluno.N2 = N2;
    novoAluno.N3 = N3;
    novoAluno.N4 = N4;
    novoAluno.MF = MF;

    return novoAluno;
}

/**
 * Aloca uma tabela hash com todas as posições livres (NULL).
 * @param {int} TABLE_SIZE - Quantidade de posições da tabela.
 * @returns {Hash*} Ponteiro para a tabela criada, ou NULL se faltar memória.
 */
Hash* criaHash (int TABLE_SIZE)
{
    Hash* ha = (Hash*) malloc (sizeof (Hash));
    if (ha != NULL) {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc (TABLE_SIZE * sizeof (struct aluno*));
        if (ha->itens == NULL)
        {
            free (ha);
            return NULL;
        }
        ha->qtd = 0;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            ha->itens[i] = NULL;
    }
    return ha;
 }
 
/**
 * Libera toda a memória da tabela hash: cada aluno, o vetor de itens e a própria tabela.
 * @param {Hash*} ha - Tabela hash a ser liberada (pode ser NULL).
 * @returns {void}
 */
void liberaHash (Hash* ha) 
{
     if (ha != NULL)
     {
         int i;
         for (i = 0; i < ha->TABLE_SIZE; i++)
         {
             if (ha->itens[i] != NULL)
                free (ha->itens[i]);
         }
         free (ha->itens);
         free (ha);
     }
 }

/**
 * Função de hash pelo método da divisão: resto da chave pelo tamanho da tabela.
 * @param {int} chave - Chave a ser espalhada (ex.: matrícula).
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Posição entre 0 e TABLE_SIZE - 1.
 */
int chaveDivisao (int chave, int TABLE_SIZE)
{
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;
}

/**
 * Função de hash pelo método da multiplicação, usando a constante A ≈ 0,618 (razão áurea).
 * @param {int} chave - Chave a ser espalhada.
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Posição entre 0 e TABLE_SIZE - 1.
 */
int chaveMultiplicacao (int chave, int TABLE_SIZE)
{
    float A = 0.6180339887; 
    float val = chave * A;
    val = val - (int) val;
    return (int) (TABLE_SIZE * val);
}

/**
 * Função de hash pelo método da dobra: combina partes dos bits da chave com XOR.
 * @param {int} chave - Chave a ser espalhada.
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Posição calculada para a chave.
 */
int chaveDobra (int chave, int TABLE_SIZE)
{
    int num_bits = 10;
    int parte1 = chave >> num_bits;
    int parte2 = chave & (TABLE_SIZE - 1);
    return (parte1 ^ parte2);
}

/**
 * Converte uma string em um valor inteiro, para ser usada como chave no hash.
 * @param {char*} str - String a ser convertida (ex.: nome do aluno).
 * @returns {int} Valor numérico calculado a partir dos caracteres da string.
 */
int valorString (char *str)
{
    int i, valor =7;
    int tam = strlen(str);
    for (i = 0; i < tam; i++)
        valor = 31 * valor + (int) str[i];
    return valor;
}

/**
 * Insere um aluno na tabela sem tratar colisões: se a posição já estiver
 * ocupada, o aluno anterior é sobrescrito.
 * @param {Hash*} ha - Tabela hash.
 * @param {struct aluno} al - Aluno a ser inserido (copiado para a tabela).
 * @returns {int} 1 se inseriu; 0 se a tabela é NULL, está cheia ou faltou memória.
 */
int insereHash_SemColisao (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    //int chave = valorString (al.nome);
    int pos = chaveDivisao (chave, ha->TABLE_SIZE);
    struct aluno* novo;
    novo = (struct aluno*) malloc (sizeof (struct aluno));
    if (novo == NULL)
        return 0;
    *novo = al;
    ha->itens[pos] = novo;
    ha->qtd++;
    return 1;
}

/**
 * Busca um aluno pela matrícula em uma tabela sem tratamento de colisões.
 * @param {Hash*} ha - Tabela hash.
 * @param {int} mat - Matrícula procurada.
 * @param {struct aluno*} al - Saída: recebe uma cópia dos dados do aluno encontrado.
 * @returns {int} Posição do aluno na tabela, ou -1 se não for encontrado.
 */
int buscaHash_Semcolisao (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL)
        return -1;
    int pos = chaveDivisao (mat, ha->TABLE_SIZE);
    if (ha->itens[pos] == NULL || (ha->itens[pos])->matricula != mat)
        return -1;
    *al = *(ha->itens[pos]);
    return pos;
}

/**
 * Sondagem linear: calcula a i-ésima posição alternativa em caso de colisão.
 * @param {int} pos - Posição original calculada pela função de hash.
 * @param {int} i - Número da tentativa (0, 1, 2, ...).
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Nova posição a ser testada.
 */
int sondagemLinear (int pos, int i, int TABLE_SIZE)
{
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

/**
 * Sondagem quadrática: calcula a i-ésima posição alternativa usando
 * pos + 2i + 5i² em caso de colisão.
 * @param {int} pos - Posição original calculada pela função de hash.
 * @param {int} i - Número da tentativa (0, 1, 2, ...).
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Nova posição a ser testada.
 */
int sondagemQuadratica (int pos, int i, int TABLE_SIZE)
{
    pos = pos + 2*i + 5*i*i;
    return (pos & 0x7FFFFFFF % TABLE_SIZE);
}

/**
 * Duplo hash: calcula a i-ésima posição alternativa combinando duas funções de hash.
 * @param {int} H1 - Posição original calculada pela primeira função de hash.
 * @param {int} chave - Chave original, usada na segunda função de hash.
 * @param {int} i - Número da tentativa (0, 1, 2, ...).
 * @param {int} TABLE_SIZE - Tamanho da tabela.
 * @returns {int} Nova posição a ser testada.
 */
int duploHash (int H1, int chave, int i, int TABLE_SIZE)
{
    int H2 = chaveDivisao (chave, TABLE_SIZE-1) +1;
    return ((H1 + i*H2) & 0x7FFFFFFF) % TABLE_SIZE;
}

/**
 * Insere um aluno tratando colisões por endereçamento aberto (sondagem linear).
 * @param {Hash*} ha - Tabela hash.
 * @param {struct aluno} al - Aluno a ser inserido (copiado para a tabela).
 * @returns {int} 1 se inseriu; 0 se a tabela é NULL, está cheia ou faltou memória.
 */
int insereHash_EnderAberto (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    //int chave = valorString (al.nome);
    int i, pos, newPos;
    pos = chaveDivisao(chave, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear (pos, i, ha->TABLE_SIZE);
        //newPos = sondagemQuadratica (pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL)
        {
            struct aluno* novo;
            novo = (struct aluno*) malloc (sizeof(struct aluno));
            if (novo == NULL)
                return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

/**
 * Busca um aluno pela matrícula em uma tabela com endereçamento aberto (sondagem linear).
 * @param {Hash*} ha - Tabela hash.
 * @param {int} mat - Matrícula procurada.
 * @param {struct aluno*} al - Saída: recebe uma cópia dos dados do aluno encontrado.
 * @returns {int} 1 se encontrou; 0 caso contrário.
 */
int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL)
        return 0;
    int i, pos, newPos;
    pos = chaveDivisao (mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear (pos, i, ha->TABLE_SIZE);
        //newPos = sondagemQuadratica (pos, i, ha->TABLE_SIZE);
        //newPos = duploHash (pos, mat, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL)
            return 0;
        if (ha->itens[newPos]->matricula == mat)
        {
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}
