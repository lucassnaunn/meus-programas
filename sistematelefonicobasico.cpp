#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


struct telefone
{
	int ddd;
	int telefone;
	char proprietario[30];
};

void escrevernoarquivo(struct telefone novo){
	FILE *ftelefone;
	ftelefone=fopen("C:\\tempconta\\registrotelefonico.txt", "a");
	if(ftelefone==NULL)
	{
		printf("\narquivo nao encontrado\n");
		system("pause");
		exit(1);
	}
	fprintf(ftelefone, "%d %d %s\n", novo.ddd, novo.telefone, novo.proprietario);
	fclose(ftelefone);
}

int lerarquivo(struct telefone novo[100], int *totaldetelefone){
	*totaldetelefone=0;
	FILE *ftelefone;
	ftelefone=fopen("C:\\tempconta\\registrotelefonico.txt", "r");
	if(ftelefone==NULL)
	{
		printf("\narquivo nao encontrado\n");
		system("pause");
		exit(1);
	}
	while(fscanf(ftelefone, "%d %d %s", &novo[*totaldetelefone].ddd, &novo[*totaldetelefone].telefone, 
	&novo[*totaldetelefone].proprietario)==3)
	{
	(*totaldetelefone)++;	
	}
	return 0;
}




int main(){
	int continuar=1;
	struct telefone novo[100];
	int operacoes;
	int totaldetelefone;
	int admin=123456;
	char testarusuario[20];
	int senhadoadmin;
	int i;
	lerarquivo(novo, &totaldetelefone);
	FILE *ftelefone;
	
	while(continuar)
	{
		printf("\n\n\n");
  	  	printf("\t\t\t\t\tL        CCCCC    N   N\n");
  		printf("\t\t\t\t\tL        C        NN  N\n");
  		printf("\t\t\t\t\tL        C        N N N\n");
   		printf("\t\t\t\t\tL        C        N  NN\n");
  		printf("\t\t\t\t\tLLLLL    CCCCC    N   N\n");
  		printf("\n\n\n");
  		printf("\t\t\t\t\t    SISTEMA TELEFONICO");
		printf("\n\n\t\t\t\t\t    opcoes disponiveis!!\n\n");
		printf("\n\t\t\t\t      OPCAO 1-CADASTRAR NOVO NUMERO TELEFONICO\n");
		printf("\n\t\t\t\t      OPCAO 2-VERIFICAR NUMEROS TELEFONICOS\n");
		printf("\n\t\t\t\t      OPCAO 3-ENCERRAR O PROGRAMA\n");

		scanf("%d", &operacoes);
		if(operacoes==1)
		{
			system("cls");
			printf("\n\t\t\t\t\t    digite o DDD desejado:");
			scanf("%d", &novo[totaldetelefone].ddd);
			getchar();
			printf("\n\t\t\t\t\t    digite o numero do cliente:");
			scanf("%d", &novo[totaldetelefone].telefone);
			printf("\n\t\t\t\t\t    nome do proprietario:");
			scanf(" %[^\n]", &novo[totaldetelefone].proprietario);
			escrevernoarquivo(novo[totaldetelefone]);
			totaldetelefone++;
			printf("\n\n\t\t\t\t\t***NUMERO REGISTRADO COM SUCESSO***\n:");
			printf("\n\n\t\t\t\t\tdeseja voltar para o menu? se sim, digite 1\n\n\n\t\t\t\t\tse nao, digite 2 para encerrar o programa\n\n");
			printf("\n\t\t\t\t\tdigite a opcao:");
			scanf("%d", &continuar);
			if(continuar==1)
			{
				system("cls");
			}
			else
			{
				return 0;
			}
		}
		if(operacoes==2)
		{
			system("cls");
			printf("\n\n\t\t\t\tAPENAS ADMINISTRADORES PODEM VER OS REGISTROS TELEFONICOS!\n");
			printf("\n\n\n\t\t\t\t\t\t1-SOU ADMINISTRADOR\n");
			printf("\n\n\t\t\t\t\t\t2-VOLTAR PARA O MENU\n");
			printf("\n\n\t\t\t\t\t\tdigite a opcao desejada:");
			scanf("%d", &admin);
			if(admin==1)
			{
				printf("\n\n\t\t\t\t\t\tdigite o usuario do admin:");
				scanf("%s", testarusuario);
				if(strcmp(testarusuario, "adminfacil")==0)
				{
					printf("\n\t\t\t\t\t\tdigite a senha do admin:"); 
					scanf("%d", &senhadoadmin);
					if(senhadoadmin==123456)
					{
						system("cls");
						printf("\n\n\t\t\t\t************ACESSO LIBERADO AO ADMINISTRADOR************");
						printf("\n\n");
						for(i=0; i<totaldetelefone; i++)
						{
							printf("\n\n\t\t\t\t\t\tddd=(%d)%d nome: %s\n", novo[i].ddd, novo[i].telefone, novo[i].proprietario);		
						}
					}
				}
			}
			printf("\n\n\t\t\t\t\tdeseja voltar para o menu? se sim, digite 1\n\n\n\t\t\t\t\tse nao, digite 2 para encerrar o programa\n\n");
			printf("\n\t\t\t\t\tdigite a opcao:");
			scanf("%d", &continuar);
			if(continuar==1)
			{
				system("cls");
			}
			else
			{
				return 0;
			}							
		}
		if(operacoes==3)
		{
			system("pause");
			return 0;
		}
}
}