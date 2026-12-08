/* TODO:
 * [x] HASHING FUCTION
 * [x] HASH TABLE
 * [x] CHAINING 
 * [x] COLLISION FIX
 * [x] REALLOC HASH TABLE
 * [x] REFACTOR THE HASH TABLE STRUCT
 * [x] REFACTOR THE HASH TABLE STRUCT AGAIN 
 * [ ] ARENA USE
*/
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


#define VECTOR_IMPLEMENTATION
#include "vector.h"

#define IS_NULL(x)  if(x == NULL) { \
   	exit(1);								\
}	

enum {
	//tamanho da hash, vai ser nosso modulo da função de hash polinomial
	BUCKET_SIZE = 3,
	//vai ser nossa base da função de hash polinomial
	PRIMUS = 31,
	//enums de status para a hashTable
	HASH_OK = 0,
	HASH_INVALID = 1,
	HASH_BUCKET_FULL = 2
};


typedef struct {
	int *chain;
	int *occupied;
	char *keys[];
}bucket;

typedef struct{
	bucket* bucket;
	int capacity;
}hashTable;

hashTable *tempHash;


int isBucketFull(hashTable *hash, bucket *bkt);


//função para converter um array de chars para um vetor de valores ASCII equivalentes
vector *charToAscii(char *chars, vector *vt){
	size_t length = strlen(chars);
	int len = (int) length;
	for(int i = 0; i < len; i++){
		char temp = chars[i];
		pushVector(vt, temp);
	}
	return vt;
}




//função que calcula o hash polinomial, basicamente ela transforma uma string em uma chave que será o local onde armazenaremos o valor informado
int calculateHash(char* chars){

	vector *vt = initVector(BUCKET_SIZE);
	charToAscii(chars, vt);

	int hash = 0;
	int temp = 0; 
	//calculamos o hash caractere por caractere, ao inves de calcular as potencias gigantes
	for(int i = 0; i < vt->length; i++){
		temp = ( (PRIMUS*hash) + vt->items[i]);
		hash = temp % BUCKET_SIZE;
	}
	hash = temp % BUCKET_SIZE;
	//hash = temp;
	freeVector(vt);
	return hash;
}

//função que inicializa a bucket
hashTable *hashInit(){

	//aloco o hashTable na memoria
	hashTable *bkt = (hashTable *) malloc(BUCKET_SIZE * sizeof(hashTable));	
	

	//aloco o hash table na memoria e a chain 
	for(int i = 0; i < BUCKET_SIZE; i++){
		bkt[i].bucket = calloc(1, sizeof(bucket) +  BUCKET_SIZE * sizeof(char *));

		if(bkt[i].bucket == NULL){
			printf("Cannot allocate memory to hashTable.bucket");
			return NULL;
		}

		bkt[i].bucket->chain = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].bucket->occupied = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].capacity = BUCKET_SIZE;	
		if(bkt[i].bucket->chain == NULL || bkt[i].bucket->occupied == NULL){
			printf("Cannot allocate memory to hashTable.bucket->x");
			return NULL;
		}
	}
	return bkt;
}

//insere um valor na hash table
int hashInsert(hashTable *bkt,char *key ,int value){
	if(bkt == NULL || key == NULL){
		return HASH_INVALID;
	}

	int hash = calculateHash(key);
	for(int i = 0; i < BUCKET_SIZE; i++){
		for(int j = 0; j < bkt[i].capacity; j++){
			//verifica se a posição já foi ocupada
			//se estiver vazia o resultado será 0
			if(bkt[hash].bucket->occupied[j] == 0){
				bkt[hash].bucket->chain[j] = value;
				bkt[hash].bucket->occupied[j] = 1;
				//strdup duplica a string key para o valor de keys, retorna um ponteiro para a localização da string. Melhor que usar a key pura(mexer com strings em C é uma merda
				bkt[hash].bucket->keys[j] = strdup(key);
				return HASH_OK;
			}	
		}
	}
	fprintf(stderr, "Error: Bucket %d is already full, cannot insert value key['%s']:%d\n",hash,key,value);
	return HASH_BUCKET_FULL;
}

//procura um valor na hash table
//hulk gosta de função que não funciona
//FODASE EU VOU SER O MELHOR PROGRAMADOR DO MUNDO
int hashSearch(hashTable *bkt, char *key){
	if(key == NULL || bkt == NULL){
		return 1;
	}

	int hash = calculateHash(key);

	for(int i = 0; i < bkt->capacity; i++){
				//compara a string de keys[i] com a key informada
				if(strcmp(bkt[hash].bucket->keys[i], key) == 0){
					return bkt[hash].bucket->chain[i];
				}
	}	

	printf("Key not found\n");
	return 1;
}

//imprime toda hashTable
void printHashTable(hashTable *bkt){
	if(bkt == NULL)
		return;
	for(int i = 0; i < BUCKET_SIZE; i++){
		for (int j = 0; j < bkt[i].capacity; j++){
			printf("BUCKET[%d] VALUE[%d]\n",i, bkt[i].bucket->chain[j] );
		}
	}	
}

//função que realoca a hashTable
hashTable *reallocHashTable(hashTable *bkt){
	if(bkt == NULL)
		return NULL;

	//calculamos o novo tamanho
	size_t test = pow(sizeof(*bkt), bkt->capacity);
							
	//crimaos um novo hash temporario para poder trabalhar com os dados de bkt com segurança	
	tempHash = malloc(test);	

	if(tempHash == NULL){
		printf("Cannot allocate memory to hashTable.bucket");
		return NULL;
	}

	//alocamos tempHash
	for(int i = 0; i < bkt->capacity ; i++){
		int bucketsFull = isBucketFull(bkt,bkt[i].bucket);
		if(bucketsFull){
			tempHash[i].bucket = calloc(1, sizeof(*bkt->bucket) + bkt->capacity * 2 * sizeof(char *) );

			if(tempHash[i].bucket == NULL){
				printf("Cannot allocate memory to hashTable.bucket");
				return NULL;
			}

			tempHash[i].bucket->chain = (int *) calloc(bkt->capacity*2, sizeof(int));
			tempHash[i].bucket->occupied = (int *) calloc(bkt->capacity*2, sizeof(int));
			if(tempHash[i].bucket->chain == NULL || tempHash[i].bucket->occupied == NULL){
				printf("Cannot allocate memory to hashTable.bucket->x");
				return NULL;
			}
			//definimos a nova capacidade
			tempHash[i].capacity = bkt[i].capacity * 2;
		}else{
			tempHash[i].bucket = calloc(1, sizeof(*bkt->bucket) + bkt->capacity * sizeof(char *) );
			tempHash[i].bucket->chain = (int *) calloc(bkt->capacity, sizeof(int));
			tempHash[i].bucket->occupied = (int *) calloc(bkt->capacity, sizeof(int));
			if(tempHash[i].bucket->chain == NULL || tempHash[i].bucket->occupied == NULL){
				printf("Cannot allocate memory to hashTable.bucket->x");
				return NULL;
			}
			tempHash[i].capacity = bkt[i].capacity;
		}
	}

	//copiamos os dados de bkt para tempHash
	for(int i = 0; i < bkt->capacity; i++){
		int bucketsFull = isBucketFull(bkt,bkt[i].bucket);
		if(bucketsFull){
			for (int j = 0; j < bkt->capacity; j++){
				tempHash[i].bucket->chain[j] = bkt[i].bucket->chain[j];	
				tempHash[i].bucket->occupied[j] = bkt[i].bucket->occupied[j];	
				tempHash[i].bucket->keys[j] = bkt[i].bucket->keys[j];	
				//liberamos o espaço de keys no bkt 
				bkt[i].bucket->keys[j] = NULL;
			}
		}
	}	

	//liberamos o bkt
	for (int i = 0; i < bkt->capacity; i++) {
		bucket *old = bkt[i].bucket;

		if (old == NULL)
			continue;

		free(old->chain);
		free(old->occupied);
		free(old);
	}
	free(bkt);

	return tempHash;
}

//TODO
//não sei como fazer isso funcionar KAKAKAK
int isBucketFull(hashTable *hash, bucket *bkt){
	if(bkt == NULL || hash == NULL)
		return -1;
	if(bkt->occupied[hash->capacity-1] == 0)
		return 0;
	
	return 1;
}

//função para liberar a memoria da hashtable
void freeHashTable(hashTable *bkt){
	if(bkt == NULL)
		return;


	if(bkt->bucket != NULL){
			for(int i = 0; i < BUCKET_SIZE; i++){
				//só para simplificar o uso de bucket
				bucket *p = bkt[i].bucket;
				if (p == NULL) continue;

				for(int j = 0; j < bkt[i].capacity; j++){
					free(p->keys[j]);	
				}
				free(p->chain);	
				free(p->occupied);	
				free(p);	
			}
	}
		free(bkt);	
}

int main(void){

	hashTable *bkt = hashInit();

	char *k1 = "eu amo sonic";
	int v1 = 20;
	hashInsert(bkt,k1,v1);

	char *k2 = "miguel";
	int v2 = 21;
	hashInsert(bkt,k2,v2);

	
	char *k3 = "a";
	int v3 = 22;
	hashInsert(bkt,k3,v3);


	char *k4 = "k";
	int v4 = 23;
	hashInsert(bkt,k4,v4);


	char *k5 = "s";
	int v5 = 24;
	hashInsert(bkt,k5,v5);


	char *k6 = "w";
	int v6 = 25;
	hashInsert(bkt,k6,v6);


	printHashTable(bkt);
	
	bkt = reallocHashTable(bkt);
	// ==== os que dão erro
	printf("|||||||||||||||||||||||||||||||||||||||||||||||||||||| \n");
	char *k7 = "t";
	int v7 = 26;
	hashInsert(bkt,k7,v7);

	char *k8 = "odeio isso";
	int v8 = 28;
	hashInsert(bkt,k8,v8);	
	
	char *k9 = "porra";
	int v9 = 29;
	hashInsert(bkt,k9,v9);	

	// ====
	char *k10 = "0";
	int v10 = 30;
	hashInsert(bkt,k10,v10);	

	printHashTable(bkt);

	freeHashTable(bkt);
	return 0;
}
