#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

struct conta
{
	int numerodaconta;
	int cpfdaconta;
	int senhadaconta;
	float saldo;
};

void escrevernovascontas(struct conta nova){
	FILE *fbanco;
	fbanco=fopen("C:\\tempconta\\contascriadas1.txt", "a");
	if(fbanco==NULL)
	{
		printf("arquivo não encontrado!!\n");
		system("pause");
		exit(1);
	}
		fprintf(fbanco, "%d %d %d %.2f\n", nova.numerodaconta, nova.cpfdaconta, nova.senhadaconta, nova.saldo);	
	fclose(fbanco);
}

int lercontascriadas(struct conta nova[100], int *totaldecontas){
	*totaldecontas=0;
	FILE *fbanco;
	fbanco=fopen("C:\\tempconta\\contascriadas1.txt", "r");
	if(fbanco==NULL)
	{
		printf("arquivo inexistente!!\n");
		system("pause");
		exit(1);
	}	
	while(fscanf(fbanco, "%d %d %d %f", &nova[*totaldecontas].numerodaconta, &nova[*totaldecontas].cpfdaconta,
	 &nova[*totaldecontas].senhadaconta, &nova[*totaldecontas].saldo)==4)
	{
	(*totaldecontas)++;
	}
	fclose(fbanco);
	return 0;
}
void atualizarcontas(struct conta nova[100], int totaldecontas){
	int i;
	FILE *fbanco;
	fbanco=fopen("C:\\tempconta\\contascriadas1.txt", "w");
	if(fbanco==NULL)
	{
		printf("arquivo inexistente!!\n");
		system("pause");
		exit(1);
	}
	for(i=0; i<totaldecontas; i++)
	{
		fprintf(fbanco,"%d %d %d %.2f", nova[i].numerodaconta, nova[i].cpfdaconta, nova[i].senhadaconta, nova[i].saldo);
	}	
	fclose(fbanco);
}
int main(){
	
	int i;
	int j;
	int k;
	int operacoes;
	int acessoaconta;
	int senhadaconta;
	int cpfdaconta;
	int continuar=1;
	int totaldecontas=0;
	float valor;
	float valordesaque;
	struct conta nova[100];
	lercontascriadas(nova, &totaldecontas);
	
	FILE *fbanco;

	while(continuar){	
	
		printf("\t\t\t*************************************************");
		printf("\n\t\t\t\t****SISTEMA DE CONTA BANCARIA**** ");
		printf("\n\t\t\t\t  *****************************");
		printf("\n\t\t\t\t   ***************************");
		printf("\n\t\t\t\t         BANCO ALGUMA MARCA");
		printf("\n\t\t\t\t         ******      ******");
		printf("\n\t\t\t\t       ********      ********");
		printf("\n\t\t\t\t    ***********      ************");

		printf("\n\n\n\n\nOPERACOES DISPONIVEIS\n\n");
		printf("1-CRIAR CONTA\n\n");
		printf("2-CONSULTAR CONTA\n\n");
		printf("3-EFETUAR DEPOSITO\n\n");
		printf("4-EFETUAR SAQUE\n\n");
		printf("5-SAIR DO MENU\n\n");
		
		printf("qual operacao voce quer fazer ?");
		scanf("%d", &operacoes );
		
		if(operacoes==1)
		{
			printf("\n\ndigite o numero da conta:");
			scanf("%d", &nova[totaldecontas].numerodaconta);
			printf("\n\ndigite o cpf do usuario:");
			scanf("%d", &nova[totaldecontas].cpfdaconta);
			printf("\n\ndigite a senha da conta:");
			scanf("%d", &nova[totaldecontas].senhadaconta);
			printf("\n\nSALDO ZERO");
			nova[totaldecontas].saldo=0;
			escrevernovascontas(nova[totaldecontas]);	
			totaldecontas++;
			printf("\n\n\n\n********CONTA CRIADA*******");
			printf("\n\n\ndeseja voltar ao menu principal? se sim digite 1:");
			scanf("%d", &continuar);
			if(continuar==1){
				system("cls");
			}
		}
		if(operacoes==5)
		{
			exit(0);
		}
		
		if(operacoes==3)
		{
			printf("\n\ndigite o numero da conta que vai fazer o deposito: ");
			scanf("%d", &acessoaconta);
			printf("\n\nconfirme o cpf da conta:");
			scanf("%d", &cpfdaconta);
			printf("\n\ndigite a senha da conta:");
			scanf("%d", &senhadaconta);
			printf("\n\ndigite o valor para deposito:");
			scanf("%f", &valor);
		
			int achouconta=0;
			int numerodaconta;
			for(j=0; j<totaldecontas; j++)
			{
				if(acessoaconta==nova[j].numerodaconta)
				{
					if(cpfdaconta==nova[j].cpfdaconta)
					{
						if(senhadaconta==nova[j].senhadaconta)
						{
							achouconta=1;
							if(achouconta==1)
							{
			     				nova[j].saldo+=valor;
			     				atualizarcontas(nova, totaldecontas);
							}
						}
					}
				}
			}
			if(achouconta==1)
			{
			printf("\n\nvalor de %.2f depositado na conta: %d de cpf %d\n\n", valor, acessoaconta, cpfdaconta);
			}
			else
			{
				printf("\n\n\nconta nao encontrada");
			}
			printf("\n\ndigite 1 para voltar ao menu inicial:");
			scanf("%d" , &continuar);
			if(continuar==1)
			{
				system("cls");			
			}
		}
		if(operacoes==4)
		{
			printf("\n\ndigite o numero da conta para fazer o saque: ");
			scanf("%d", &acessoaconta);
			printf("\n\nconfirme o cpf da conta:");
			scanf("%d", &cpfdaconta);
			printf("\n\nconfirme a senha da conta: ");
			scanf("%d", &senhadaconta);
			printf("\n\ndigite o valor de saque: ");
			scanf("%f", &valordesaque);
			
			int achoucontaparasaque=0;
			for(k=0; k<totaldecontas; k++)
			{
				if(acessoaconta==nova[k].numerodaconta)
				{
					if(cpfdaconta==nova[k].cpfdaconta)
					{
						if(senhadaconta==nova[k].senhadaconta)
						{
							if(nova[k].saldo>=valordesaque)
							{
								achoucontaparasaque=1;
								nova[k].saldo=nova[k].saldo-valordesaque;
								atualizarcontas(nova, totaldecontas);

							}
						}
					}
				}
			}
			if(achoucontaparasaque==1)
			{
				printf("\n\nvalor de saque de %.2f da conta (%d) efetuado com sucesso\n", valordesaque, acessoaconta);
			}
			else if(achoucontaparasaque==0)
			{
				printf("\n\nsaldo insuficiente para saque:");
			}
			printf("\n\ndigite 1 para voltar ao menu inicial:");
			scanf("%d" , &continuar);
			if(continuar==1)
			{
				system("cls");			
			}			
		}
		if(operacoes==2)
		{
			
			printf("\n\ndigite o numero da conta que voce quer acessar:");
			scanf("%d", &acessoaconta);
			printf("\n\nconfirme o cpf da conta:");
			scanf("%d", &cpfdaconta);	
			printf("\n\nconfirme a senha da conta:");
			scanf("%d", &senhadaconta);		
			int contanaolocalizada=0;
			for(i=0; i<totaldecontas; i++)
			{
			if(acessoaconta==nova[i].numerodaconta)
			{
				if(cpfdaconta==nova[i].cpfdaconta)
				{
					if(senhadaconta==nova[i].senhadaconta)
					{
						contanaolocalizada=1;
						printf("\n\nsuas informacoes sao: [%d] [%d]", nova[i].numerodaconta, nova[i].cpfdaconta);	
						printf("\nSALDO DE : %.2f ", nova[i].saldo);	
						printf("\n\n\ndeseja voltar ao menu principal? se sim digite 1:");
						scanf("%d", &continuar);
						if(continuar==1)
						{
							system("cls");
						}
					}
				}
			}
			}
			if(contanaolocalizada==0)
			{
				printf("\nessa conta nao existe!\n");
				printf("deseja voltar para o menu? se sim, digite 1:\n");
				scanf("%d", &continuar);
				if(continuar==1)
				{
					system("cls");
				}
			}
	}
	}
}
