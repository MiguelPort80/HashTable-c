/* TODO:
 * [x] HASHING FUCTION
 * [x] HASH TABLE
 * [x] CHAINING 
 * [ ] COLLISION FIX
 * [ ] REALLOC HASH TABLE
 * [ ] ARENA USE
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VECTOR_IMPLEMENTATION
#include "vector.h"

#define ARRAY_LENGTH(x) (sizeof(x) / sizeof((x)[0]))
enum {
	//tamanho da hash, vai ser nosso modulo da função de hash polinomial
	BUCKET_SIZE = 3,
	//vai ser nossa base da função de hash polinomial
	PRIMUS = 31,
};


typedef struct {
	int *chain;
	int *hashes;
	int *occupied;
	char *keys[];
}bucket;

typedef struct{
	bucket* bucket;
}hashTable;



//função para liberar a memoria da hashtable
void freeHashTable(hashTable *bkt){
	if(bkt != NULL){
		for(int i = 0; i < BUCKET_SIZE; i++){
			free(bkt[i].bucket->hashes);	
			free(bkt[i].bucket->chain);	
			free(bkt[i].bucket->occupied);	
			free(bkt[i].bucket);	
		}
		free(bkt);	
	}
}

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
	//vetor temporario apenas para converter chars para ascii
	vector *tempVector = initVector(BUCKET_SIZE);

	//aloco o hashTable na memoria
	hashTable *bkt = (hashTable *) malloc(BUCKET_SIZE * sizeof(hashTable));	
	

	//aloco o hash table na memoria e a chain 
	for(int i = 0; i < BUCKET_SIZE; i++){
		bkt[i].bucket = (bucket *) malloc(BUCKET_SIZE * sizeof(bucket));

		if(bkt[i].bucket == NULL){
			printf("Cannot allocate memory to hashTable.bucket");
			return NULL;
		}

		bkt[i].bucket->chain = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].bucket->hashes = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].bucket->occupied = (int *) calloc(BUCKET_SIZE, sizeof(int));
		if(bkt[i].bucket->chain == NULL || bkt[i].bucket->hashes == NULL || bkt[i].bucket->occupied == NULL){
			printf("Cannot allocate memory to hashTable.bucket->x");
			return NULL;
		}
	}
		
	freeVector(tempVector);
	return bkt;
}

//insere um valor na hash table
int hashInsert(hashTable *bkt,char *key ,int value){
	if(bkt == NULL || key == NULL){
		return 1;
	}

	int hash = calculateHash(key);
	for(int i = 0; i < BUCKET_SIZE; i++){
		//verifica se a posição já foi ocupada
		//se estiver vazia o resultado será 0
		if(bkt[hash].bucket->occupied[i] == 0){
			bkt[hash].bucket->chain[i] = value;
			bkt[hash].bucket->hashes[i] = hash;
			bkt[hash].bucket->occupied[i] = 1;
			bkt[hash].bucket->keys[i] = key;
			return 0;
		}	
	}

	return 1;
}

//procura um valor na hash table
//hulk gosta de função que não funciona
//FODASE EU VOU SER O MELHOR PROGRAMADOR DO MUNDO
int hashSearch(hashTable *bkt, char *key){
	if(key == NULL || bkt == NULL){
		return 1;
	}

	int hash = calculateHash(key);

	for(int i = 0; i < BUCKET_SIZE; i++){
			if(bkt[hash].bucket->hashes[i] == hash){
				if(strcmp(bkt[hash].bucket->keys[i], key) == 0){
					return bkt[hash].bucket->chain[i];
				}
			}
	}	

	printf("Key not found\n");
	return 1;
}

int main(void){

	hashTable *bkt = hashInit();

	char *k1 = "eu amo sonic";
	int v1 = 20;
	hashInsert(bkt,k1,v1);

	char *k2 = "miguel";
	int v2 = 21;
	hashInsert(bkt,k2,v2);

	printf("search 1 %d\n", hashSearch(bkt,k1));
	printf("search 2 %d\n", hashSearch(bkt,k2));
	
	//================== TESTE DE COLISÃO ===================

	char *k3 = "a";
	int v3 = 22;
	hashInsert(bkt,k3,v3);

	printf("search 3 %d\n", hashSearch(bkt,k3));

	char *k4 = "k";
	int v4 = 23;
	hashInsert(bkt,k4,v4);

	printf("search 4 %d\n", hashSearch(bkt,k4));


	printf("%ld \n", sizeof(bucket));
	freeHashTable(bkt);
	return 0;
}
