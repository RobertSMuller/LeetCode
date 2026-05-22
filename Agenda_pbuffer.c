#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* 
  ORGANIZAÇÃO DO pBuffer:
  [0-3]   (int)   - Quantidade de pessoas cadastradas
  [4-7]   (int)   - Opção do menu / Variável auxiliar
  [8-27]  (char)  - nome
  [28-31] (int)   - idade
  [32-51] char    - email
  */

int main() {
  void *pBuffer= malloc (sizeof(int)*2);
// Inicializa contador de pessoas em 0
*(int *)pBuffer = 0;

    while (*(int *)pBuffer!=-1) {
        printf("\n1- Adicionar\n2- Remover\n3- Buscar\n4- Listar\n5- Sair\nEscolha: ");
        
        // Usa o espaço [4-7] para guardar a escolha do menu
        scanf("%d", (int *)(pBuffer + sizeof(int)));
        getchar(); // Limpa buffer
  
        if (*(int *)(pBuffer + sizeof(int)) == 5) {// sair
            free(pBuffer);
            break;
        } else if (*(int *)(pBuffer + sizeof(int)) == 1) {// 1- Adicionar Pessoa
        
        int qtd = *(int *)pBuffer;
        pBuffer = realloc(pBuffer, 8 + (qtd + 1) * 44);
       

        void *posicaoAtual = pBuffer + 8 + (qtd * 44);

        printf("Nome: ");
        fgets((char *)posicaoAtual, 20, stdin);
        strtok((char *)posicaoAtual, "\n");

        printf("Idade: ");
        scanf("%d", (int *)(posicaoAtual + 20));
        getchar();

        printf("Email: ");
        fgets((char *)(posicaoAtual + 24), 20, stdin);
        strtok((char *)(posicaoAtual + 24), "\n");
      
         // atualiza  contador de pessoas em +1
        *(int *)pBuffer+=1;
        }else if (*(int *)(pBuffer + sizeof(int)) == 2){//2- Remove pessoa
        
          if (*(int *)pBuffer == 0) {
              printf("\n--- Lista vazia---\n");
          } else {
            char nomeBusca[20];
            printf("Nome para remover: ");
            fgets(nomeBusca, 20, stdin);
            strtok(nomeBusca, "\n");

        int encontrado = -1;
        // 1. Localizar o índice
        for (int i = 0; i < *(int *)pBuffer; i++) {
            char *nomeAtual = (char *)(pBuffer + 8 + (i * 44));
            if (strcmp(nomeAtual, nomeBusca) == 0) {
                encontrado = i;
                break;
            }
        }

        if (encontrado != -1) {
            // 2. Mover os dados (se não for o último da lista)
            int qtdAtual = *(int *)pBuffer;
            if (encontrado < qtdAtual - 1) {
                void *destino = pBuffer + 8 + (encontrado * 44);
                void *origem = pBuffer + 8 + ((encontrado + 1) * 44);
                int tamanhoParaMover = (qtdAtual - encontrado - 1) * 44;
                
                // memmove lida com sobreposição de memória com segurança
                memmove(destino, origem, tamanhoParaMover);
            }

            // 3. Atualizar contador e realocar
            *(int *)pBuffer -= 1;
            int novaQtd = *(int *)pBuffer;
            pBuffer = realloc(pBuffer, 8 + (novaQtd * 44));
            
            printf("\n---Removido com sucesso!---\n");
        } else {
            printf("\n---Pessoa não encontrada.---\n");
        }
    }
        }else if (*(int *)(pBuffer + sizeof(int)) == 3){//3- Buscar Pessoa
          
           if (*(int *)pBuffer == 0) {
              printf("\n--- Lista vazia---\n");
          } else {
            char nomeBusca[20];
            int encontrado = 0;
            printf("\nNome para buscar: ");
            fgets(nomeBusca, 20, stdin);
            strtok(nomeBusca, "\n");

        // 1. Localizar o índice
        for (int i = 0; i < *(int *)pBuffer; i++) {
            char *nomeAtual = (char *)(pBuffer + 8 + (i * 44));
            if (strcmp(nomeAtual, nomeBusca) == 0) {
                printf("\n");
                printf("Nome : %s\n", (char *)nomeAtual);
                printf("Idade : %d\n", *(int *)(nomeAtual + 20));
                printf("Email : %s\n\n", (char *)(nomeAtual+ 24));
                encontrado++;
                break;
            }    
        }
        if(encontrado==0){
          printf("\n---Nome não encontrado---\n");
        }

         }
        }else if (*(int *)(pBuffer + sizeof(int)) == 4) {//4- Listar Todos
          if(*(int *)pBuffer==0){
            printf("\n--- Lista vazia---\n");
          }else{
            printf("\n--- Lista de Contatos ---\n");
            char *nome = malloc(sizeof(char)*20);
            char *email = malloc(sizeof(char)*20);
            int *idade = malloc(sizeof(int));
            for(int i = 0;i<*(int*)pBuffer;i++){
             nome =  (pBuffer + 8 +i*44);
             idade =(int *)(pBuffer + 8 +i*44+20);
             email = (pBuffer + 8 +i*44+24);

                printf("%d / %d\n",i+1,*(int *)pBuffer);
                printf("Nome : %s\n",(char *)nome);
                printf("Idade : %d\n",*(int *)idade);
                printf("Email : %s\n",(char *)email);
                printf("\n");
            }
            
          }
           
            

          }

        
      
        }
    
    
    
    
    return 0;
}