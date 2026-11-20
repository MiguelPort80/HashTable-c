/* TODO:
 * [x] HASHING FUCTION
 * [x] HASH TABLE
 * [ ] CHAINING / COLLISION FIX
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
	hashTable *bkt = (hashTable *) calloc(BUCKET_SIZE , sizeof(hashTable));	
	

	//aloco o hash table na memoria e a chain 
	for(int i = 0; i < BUCKET_SIZE; i++){
		bkt[i].bucket = (bucket *) calloc(BUCKET_SIZE , sizeof(bucket));

		if(bkt[i].bucket == NULL)
			return NULL;

		bkt[i].bucket->chain = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].bucket->hashes = (int *) calloc(BUCKET_SIZE, sizeof(int));
		bkt[i].bucket->occupied = (int *) calloc(BUCKET_SIZE, sizeof(int));

	}
		//adicionamos o primeiro elemento
	//bkt[hash].bucket->chain[0] = value; 
	//bkt[hash].bucket->hashes[0] = hash; 
	//bkt[hash].bucket->occupied[0] = 1; 

	
		
	freeVector(tempVector);
	return bkt;
}


int hashInsert(hashTable *bkt,char *key ,int value){
	if(bkt == NULL || key == NULL){
		return 1;
	}

	int hash = calculateHash(key);
	for(int i = 0; i < BUCKET_SIZE; i++){
		if(bkt[hash].bucket->occupied[i] == 0){
			bkt[hash].bucket->chain[i] = value;
			bkt[hash].bucket->occupied[i] = 1;
			break;
		}	
	}
	return 0;
}


int hashSearch(hashTable *bkt, char *key){
	if(key == NULL || bkt == NULL){
		return 1;
	}

	int hash = calculateHash(key);

	for(int i = 0; i < BUCKET_SIZE; i++){
		if(bkt[hash].bucket->hashes[i] == hash){
			return bkt[hash].bucket->chain[i];
		}	
	}	

	printf("Key not found\n");
	return 1;
}

int main(void){

	char *key = "eu amo sonic";
	int value = 20;
	hashTable *bkt = hashInit();
	hashInsert(bkt,key,value);

	char *k2 = "miguel";
	int v2 = 21;
	int h2 = calculateHash(k2);
	hashInsert(bkt,k2,v2);
	printf("direct %d\n", bkt[h2].bucket->chain[0]);
	printf("search 1 %d\n", hashSearch(bkt,key));
	printf("search 2 %d\n", hashSearch(bkt,k2));


	
	freeHashTable(bkt);
	return 0;
}
