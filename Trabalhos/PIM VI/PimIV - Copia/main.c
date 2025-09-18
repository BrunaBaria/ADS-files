#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_USERS 10
#define MAX_COMPANIES 10
#define PASSWORD "1234"  // senha padrao para simplificacao

// Estrutura para cadastro de empresa
typedef struct {
    int id;
    char nome_responsavel[100];
    char telefone_responsavel[20];
    char email_responsavel[50];
    char nome_empresa[100];
    char cnpj[20];
    char razao_social[100];
    char nome_fantasia[100];
    char telefone_empresa[20];
    char endereco[200];
    char email_contato[50];
    char data_abertura[20];
} Empresa;

// Estrutura para relatorios mensais
typedef struct {
    int id_empresa;
    int residuos_tratados;
    float custo_estimado;
    char data[20];
} Relatorio;

// Variaveis globais
Empresa empresas[MAX_COMPANIES];
Relatorio relatorios[MAX_COMPANIES];
int num_empresas = 0;
int num_relatorios = 0;

// Funcoes auxiliares
void criptografar(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = texto[i] + 3;  // cifra de substituicao simples (Caesar)
    }
}

void descriptografar(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = texto[i] - 3;  // desfazendo a criptografia
    }
}

// Validacao de email simples
int validar_email(char *email) {
    return strchr(email, '@') != NULL;
}

// Validacao de data
int validar_data(char *data) {
    int dia, mes, ano;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) {
        return 0;
    }
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 0) {
        return 0;
    }
    return 1;
}

// Tela de login
int login() {
    char senha[20];
    printf("Digite a senha de acesso: ");
    scanf("%s", senha);
    if (strcmp(senha, PASSWORD) == 0) {
        printf("Login realizado com sucesso!\n");
        return 1;
    } else {
        printf("Senha incorreta.\n");
        return 0;
    }
}

// Função para cadastrar empresa com opção de saída
void cadastrar_empresa() {
    Empresa empresa;
    empresa.id = num_empresas + 1;

    printf("Digite // em qualquer campo para sair do cadastro.\n");

    printf("Nome do Responsavel: ");
    scanf(" %[^\n]", empresa.nome_responsavel);
    if (strcmp(empresa.nome_responsavel, "//") == 0) return;

    printf("Telefone do Responsavel: ");
    scanf(" %[^\n]", empresa.telefone_responsavel);
    if (strcmp(empresa.telefone_responsavel, "//") == 0) return;

    // Validação de email com opção de saída
    do {
        printf("Email do Responsavel: ");
        scanf(" %[^\n]", empresa.email_responsavel);
        if (strcmp(empresa.email_responsavel, "//") == 0) return;

        if (!validar_email(empresa.email_responsavel)) {
            printf("Email invalido. Por favor, tente novamente.\n");
        }
    } while (!validar_email(empresa.email_responsavel));

    printf("Nome da Empresa: ");
    scanf(" %[^\n]", empresa.nome_empresa);
    if (strcmp(empresa.nome_empresa, "//") == 0) return;

    printf("CNPJ: ");
    scanf(" %[^\n]", empresa.cnpj);
    if (strcmp(empresa.cnpj, "//") == 0) return;

    printf("Razao Social: ");
    scanf(" %[^\n]", empresa.razao_social);
    if (strcmp(empresa.razao_social, "//") == 0) return;

    printf("Nome Fantasia: ");
    scanf(" %[^\n]", empresa.nome_fantasia);
    if (strcmp(empresa.nome_fantasia, "//") == 0) return;

    printf("Telefone da Empresa: ");
    scanf(" %[^\n]", empresa.telefone_empresa);
    if (strcmp(empresa.telefone_empresa, "//") == 0) return;

    printf("Endereco: ");
    scanf(" %[^\n]", empresa.endereco);
    if (strcmp(empresa.endereco, "//") == 0) return;

    // Validação de email de contato com opção de saída
    do {
        printf("Email para Contato: ");
        scanf(" %[^\n]", empresa.email_contato);
        if (strcmp(empresa.email_contato, "//") == 0) return;

        if (!validar_email(empresa.email_contato)) {
            printf("Email invalido. Por favor, tente novamente.\n");
        }
    } while (!validar_email(empresa.email_contato));

    // Validação de data de abertura com opção de saída
    do {
        printf("Data de Abertura da Empresa (formato DD/MM/AAAA): ");
        scanf(" %[^\n]", empresa.data_abertura);
        if (strcmp(empresa.data_abertura, "//") == 0) return;

        if (!validar_data(empresa.data_abertura)) {
            printf("Data invalida. Por favor, tente novamente.\n");
        }
    } while (!validar_data(empresa.data_abertura));

    // Criptografando dados sensíveis
    criptografar(empresa.cnpj);
    criptografar(empresa.email_contato);

    empresas[num_empresas++] = empresa;
    printf("Cadastro realizado com sucesso! ID da Empresa: %d\n", empresa.id);
}


// Funcao para adicionar relatorios
void adicionar_relatorio() {
    int id_empresa;
    printf("Digite o ID da Empresa ou 0 para voltar: ");
    scanf("%d", &id_empresa);

    if (id_empresa == 0) {
        return;
    } else if (id_empresa > 0 && id_empresa <= num_empresas) {
        Relatorio relatorio;
        relatorio.id_empresa = id_empresa;

        printf("Quantidade de residuos ambientais tratados: ");
        scanf("%d", &relatorio.residuos_tratados);
        printf("Valor estimado de custo: ");
        scanf("%f", &relatorio.custo_estimado);

        // Salvando a data do relatorio
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        snprintf(relatorio.data, sizeof(relatorio.data), "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

        relatorios[num_relatorios++] = relatorio;
        printf("Relatorio adicionado com sucesso!\n");
    } else {
        printf("ID de Empresa invalido.\n");
    }
}

// Funcao para mostrar relatorios
void mostrar_relatorios() {
    for (int i = 0; i < num_relatorios; i++) {
        printf("Relatorio da Empresa ID %d\n", relatorios[i].id_empresa);
        printf("Data: %s\n", relatorios[i].data);
        printf("Residuos Tratados: %d\n", relatorios[i].residuos_tratados);
        printf("Custo Estimado: %.2f\n", relatorios[i].custo_estimado);
        printf("-----------\n");
    }
}

// Funcao para salvar relatorios em arquivo
void salvar_relatorios() {
    FILE *arquivo_txt = fopen("relatorios.txt", "w");
    FILE *arquivo_csv = fopen("relatorios.csv", "w");

    if (arquivo_txt && arquivo_csv) {
        fprintf(arquivo_csv, "ID_Empresa,Data,Residuos_Tratados,Custo_Estimado\n");
        for (int i = 0; i < num_relatorios; i++) {
            fprintf(arquivo_txt, "Relatorio da Empresa ID %d\n", relatorios[i].id_empresa);
            fprintf(arquivo_txt, "Data: %s\n", relatorios[i].data);
            fprintf(arquivo_txt, "Residuos Tratados: %d\n", relatorios[i].residuos_tratados);
            fprintf(arquivo_txt, "Custo Estimado: %.2f\n", relatorios[i].custo_estimado);
            fprintf(arquivo_txt, "-----------\n");

            fprintf(arquivo_csv, "%d,%s,%d,%.2f\n",
                    relatorios[i].id_empresa, relatorios[i].data,
                    relatorios[i].residuos_tratados, relatorios[i].custo_estimado);
        }
        fclose(arquivo_txt);
        fclose(arquivo_csv);
        printf("Relatorios salvos em relatorios.txt e relatorios.csv\n");
    } else {
        printf("Erro ao salvar arquivos.\n");
    }
}

// Menu principal
void menu() {
    int opcao;

do {
        printf("\nMenu Empresas:\n");
        printf("1. Cadastrar Empresa\n");
        printf("2. Listar Empresas\n");
        printf("3. Voltar ao Menu Principal\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar_empresa();
                break;
            case 2:
                printf("\nOpcoes de Relatorio:\n");
                printf("1. Adicionar Relatorio\n");
                printf("2. Mostrar Relatorios\n");
                printf("3. Salvar Relatorios (TXT e CSV)\n");
                printf("4. Voltar ao Menu Principal\n");
                printf("Escolha uma opcao: ");
                int opcao_relatorio;
                scanf("%d", &opcao_relatorio);
                if (opcao_relatorio == 1) {
                    adicionar_relatorio();
                } else if (opcao_relatorio == 2) {
                    mostrar_relatorios();
                } else if (opcao_relatorio == 3) {
                    salvar_relatorios();
                } else if (opcao_relatorio == 4) {
                    continue;
                } else {
                    printf("Opcao invalida.\n");
                }
                break;
            case 3:
                printf("Saindo...\n");
                exit(0);
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 3);
}

int main() {
    if (login()) {
        menu();
    } else {
        printf("Falha ao autenticar.\n");
    }
    return 0;
}
