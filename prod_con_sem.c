/* Disciplina: Programacao Concorrente */
/* Prof.: Silvana Rossetto */
/* Aluno: Rafael Orioli */
/* Codigo: Produtor/consumidor utilizando semáforos */

#include <stdio.h>
#include <stdlib.h> 
#include <pthread.h>
#include <semaphore.h>
#include <math.h>

//NTHREADS = número de threads consumidoras
#define NTHREADS 10
int N;
int M;
int j = 0;
int k = 0;
int *canal;
int *primos;

sem_t slotsCheios, bufferVazio, consomeBuffer;

//funcao que verifica primos
int ehPrimo(long long int n){
    int i;
    if(n<=1) return 0;
    if(n==2) return 1;
    if(n%2==0) return 0;
    for(i=3; i<sqrt(n)+1; i+=2){
        if(n%i==0) return 0;
    }
    return 1;
}

//funcao executada pela thread 1
void *produtor(void *threadid){
  while(j < N){
    sem_wait(&bufferVazio);
    do{
      canal[j%M] = j;
      j++;
      if(j%M == 0){
        for(int w = 0; w < M; w++){
          sem_post(&slotsCheios);
        }
      }
    }while(j%M > 0 & j < N);
    if(j%M != 0){
      for(int w = 0; w < j%M; w++){
          sem_post(&slotsCheios);
        }
    }
  }
  printf("Fim do produtor\n");
  pthread_exit(NULL);
}

//funcao executada pela thread 2
void *consumidor(void *threadid){
  int *tid = (int*) threadid;
  int intid = *tid - 1;
  while(j < N){
    sem_wait(&slotsCheios);
    sem_wait(&consomeBuffer);
    primos[intid] += ehPrimo((long long int)canal[k]);
    k = (k + 1)%M;
    if(k == 0){
      sem_post(&bufferVazio);
    }
    sem_post(&consomeBuffer);
  }
  printf("Fim do consumidor %d\n", *tid);
  pthread_exit(NULL);
}

//funcao principal
int main(int argc, char *argv[]){
  pthread_t tid[NTHREADS+1];
  int *id[NTHREADS+1], t;

  //--le e avalia os parametros de entrada
  if(argc<3){
    printf("Digite: %s <numero de threads>\n", argv[0]);
    return 1;
  }

  N = atoi(argv[1]);
  M = atoi(argv[2]);

  //for(t=0; t<NTHREADS; t++){
  if((primos = (int *) malloc(NTHREADS * sizeof(int))) == NULL){
    pthread_exit(NULL); return 1;
  }
  for(t=0; t<NTHREADS; t++){
    primos[t] = 0;
  }

  //for(t=0; t<M; t++){
  if((canal = (int *) malloc(M * sizeof(int))) == NULL){
    pthread_exit(NULL); return 1;
  }
  //}
  

  for(t=0; t<NTHREADS+1; t++){
    if((id[t] = malloc(sizeof(int))) == NULL){
       pthread_exit(NULL); return 1;
    }
    *id[t] = t;
  }

  //inicia os semaforos
  sem_init(&slotsCheios, 0, 0);
  sem_init(&bufferVazio, 0, 1);
  sem_init(&consomeBuffer, 0, 1);

  //cria as tres threads
  if(pthread_create(&tid[0], NULL, produtor, (void *)id[0])){ 
	  printf("--ERRO: pthread_create()\n"); exit(-1);
  }
  for(t=1; t<NTHREADS+1; t++){
    if(pthread_create(&tid[t], NULL, consumidor, (void *)id[t])){ 
      printf("--ERRO: pthread_create()\n"); exit(-1);
    }
  }

  //--espera todas as threads terminarem
  for(t=0; t<NTHREADS+1; t++){
    if(pthread_join(tid[t], NULL)){
      printf("--ERRO: pthread_join() \n"); exit(-1); 
    }
    free(id[t]);
  }
  int soma_primos = 0;
  int mais_primos = primos[0];
  int id_mais_primos = 0;
  for(t = 0; t<NTHREADS; t++){
    printf("primos[%d] = %d\n", t, primos[t]);
    soma_primos += primos[t];
    if(primos[t]>mais_primos){
      mais_primos = primos[t];
      id_mais_primos = t;
    }
  }
  printf("Quantidade de primos observados: %d\nThread consumidora que observou mais primos: %d\n", soma_primos, id_mais_primos);
  pthread_exit(NULL);
}