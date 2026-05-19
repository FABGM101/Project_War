#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

//--Variáveis globais--//
#define MAX_NOME 30
#define MAX_TERRAIN 5

//--Definição da estrutura--//
typedef struct{
	char nome[MAX_NOME];
	char cor[MAX_NOME];
	int tropas;
	int disp;
} Territorio;

//--Escolher Território--//
typedef struct{
	char user[MAX_NOME];
	int index;
}owned;

//--Função para limpar o buffer--//
void CleanBufferEntry(){
	int c;
	while((c = getchar()) != '\n' && c != EOF);
}

int main(){
	SetConsoleOutputCP(CP_UTF8); //--Possibilita o uso de carácteres especiais--//
	Territorio *Ter;
	owned *own;

	Ter = (Territorio *) calloc(MAX_TERRAIN, sizeof(Territorio));
	own = (owned *) malloc(MAX_TERRAIN * sizeof(owned));

	int TotalTerritorios = 0;
	int TotalOwned = 0;
	int option;

	do{
		printf("=========================\n");
		printf(" Menu - Cadastro paises\n");
		printf("=========================\n");
		printf("1 - Cadastrar novo país\n");
		printf("2 - Listar paises cadastrados\n");
		printf("3 - Escolher país\n");
		printf("4 - Listar paises escolhidos\n");
		printf("0 - Sair\n");
		printf("=========================\n");
		printf("Escolha uma opcao: ");

		scanf("%d", &option);
		CleanBufferEntry();

		switch(option){
		case 1:
			system("cls");
			//--Cadastro de países--//
			printf("\n--Novo pais--\n");
			if (TotalTerritorios < MAX_TERRAIN){

				//--Nome do país--//
				printf("Digite o nome do pais: ");
				fgets(Ter[TotalTerritorios].nome, MAX_NOME, stdin);

				//--Cor do país--//
				printf("Digite a cor do pais: ");
				fgets(Ter[TotalTerritorios].cor, MAX_NOME, stdin);

				//--Retirando o "\n" padrão do fgets()--//
				Ter[TotalTerritorios].nome[strcspn(Ter[TotalTerritorios].nome, "\n")] = '\0';
				Ter[TotalTerritorios].cor[strcspn(Ter[TotalTerritorios].cor, "\n")] = '\0';

				//--Quantidade de tropas--//
				printf("Digite a quantidade de tropas: ");
				scanf("%d", &Ter[TotalTerritorios].tropas);
				
				//--Limpando o buffer--//
				CleanBufferEntry();

				Ter[TotalTerritorios].disp = 1;
				TotalTerritorios++;

				//--Interface de usuário acessível--//
				printf("-------------------------\n");
				printf("Pais cadastrado com sucesso!\n");
				printf("Pressione ENTER para continuar...\n");
				getchar();
				system("cls"); //--Limpa a interface--//
				break;
			}else{
				printf("!!!!!!!!!!!!!!!!!!\n");
				printf("Maximo de paises atingido!\n");
				printf("!!!!!!!!!!!!!!!!!!\n");
				
				printf("\n");
				
				printf("Pressione ENTER para continuar...\n");
				getchar();
				system("cls");
				break;
			}
		case 2:
			system("cls");

			for (int i = 0; i < TotalTerritorios; ++i)
			{
				printf("-Pais %d-\n", i+1);
				printf("Nome do pais: %s\n", Ter[i].nome);
				printf("Cor do pais: %s\n", Ter[i].cor);
				printf("Quantidade de tropas: %d\n", Ter[i].tropas);
				if (Ter[i].disp == 1)
				{
					printf("Disponível: Sim\n");
				} else{
					printf("Disponível: não\n");
				}
				printf("-------------------------\n");
			}

			printf("Pressione ENTER para continuar...\n");
			getchar();
			system("cls");
			break;

		case 3:
			system("cls");
			printf("-------------------------\n");
			printf("-Escolha seu país-\n");

			if (TotalOwned >= MAX_TERRAIN)
			{
				printf("Limite de países excedido ou indísponivel.\n");
				printf("Pressione Enter para voltar...\n");
				getchar();
				system("cls");
				break;
			}else{
				printf("-------------------------\n");
				printf("-Países disponíveis-\n");
				int disponiveis = 0;
				for (int i = 0; i < TotalTerritorios; ++i)
				{
					if (Ter[i].disp)
					{
						printf("-#%d %s\n", i+1, Ter[i].nome);
						disponiveis++;
					}
				}
				if (disponiveis == 0)
				{
					printf("Nenhum país disponivel\n");
				}else{
					printf("Digite o número do país que deseja escolher:  ");
					int numPais = 0;
					scanf("%d", &numPais);
					CleanBufferEntry();
					int index = numPais - 1;
					if (index >= 00 && index < TotalTerritorios && Ter[index].disp)
					{
						printf("Digite seu nome:  ");
						fgets(own[TotalOwned].user, MAX_NOME, stdin);
						own[TotalOwned].user[strcspn(own[TotalOwned].user, "\n")] = '\0';
						own[TotalOwned].index = index;


						Ter[index].disp = 0;
						TotalOwned++;
						printf("-%s escolhido com sucesso!-\n",Ter[index].nome);
					}else{
						printf("!Número inválido ou país indísponivel!\n");
					}
				}
			}
			printf("Pressione Enter para continuar...\n");
			getchar();
			system("cls");
			break;

		case 4:
			system("cls");
			if (TotalOwned == 0)
			{
				printf("!Nenhum país escolhido!\n");
				printf("Pressione Enter para voltar...\n");
				getchar();
				system("cls");
				break;
			}else{
				for (int i = 0; i < TotalOwned; ++i)
				{
					int indexPais = own[i].index;
					printf("-------------------------\n");
					printf("-#%d País-\n", i+1);
					printf("-%s-\n",Ter[indexPais].nome);
					printf("-%s-\n",own[i].user);
					printf("-------------------------\n");
				}
			}
			printf("Pressione Enter para continuar...\n");
			getchar();
			system("cls");
			break;

		case 0:
			//--Sair do programa--//
			int j;
			printf("Realmente deseja sair? (y/n)");
			j = getchar();
			
			CleanBufferEntry();

			if (j == 'y' || j == 'Y')
			{
				exit(EXIT_SUCCESS); //--Fecha o terminal--//
			}else{
				system("cls");
				break;
			}

		default:
			//--Interface em caso de opções inválidas--//
			printf("Opcao invalida, tente novamente!\n");
			printf("Pressione ENTER para continuar...\n");
			break;
		}
	}while(option != 0);

	free(Ter);
	free(own);
	return 0;

}