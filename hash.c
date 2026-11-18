/* TODO:
 * [x] HASHING FUCTION
 * [ ] HASH TABLE
 * [ ] CHAINING / COLLISION FIX
 * [ ] REALLOC HASH TABLE
 * [ ] ARENA USE
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define VECTOR_IMPLEMENTATION
#include "vector.h"

#define ARRAY_LENGTH(x) (sizeof(x) / sizeof((x)[0]))

typedef struct {
	vector *chain;
}hashTable;

typedef struct{
	hashTable* hashTable;
}bucket;



enum {
	//tamanho da hash, vai ser nosso modulo da função de hash polinomial
	BUCKET_SIZE = 10,
	//vai ser nossa base da função de hash polinomial
	PRIMUS = 31,
};

//função para liberar a memoria da hashtable
void freeHashTable(bucket *bkt, int hash){
	if(bkt != NULL){
		free(bkt[hash].hashTable->chain->items);	
		free(bkt[hash].hashTable->chain);	
		free(bkt[hash].hashTable);	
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
int calculateHash(char* chars, vector *vt){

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
	return hash;
}

//função que inicializa a hashTable
bucket *hashTableInit(char *key, int value){
	//vetor temporario apenas para converter chars para ascii
	vector *tempVector = initVector(BUCKET_SIZE);

	//aloco o bucket na memoria
	bucket *bkt = (bucket *) malloc(BUCKET_SIZE * sizeof(bucket));	
	int hash = calculateHash(key, tempVector);

	//aloco o hash table na memoria e a chain 
	bkt[hash].hashTable = (hashTable *) malloc(BUCKET_SIZE * sizeof(hashTable));
	bkt[hash].hashTable->chain = initVector(1); 
	//adicionamos o primeiro elemento
	pushVector(bkt[hash].hashTable->chain, value);

		
	freeVector(tempVector);
	return bkt;
}

//TODO
int hashTableInsert(vector* vetor);
int hashTableSearch(char* key);

int main(void){
	vector *temp = initVector(BUCKET_SIZE);	
	char *key = "eu amo sonic";
	int value = 21;
	int hash = calculateHash(key, temp);

	//vetor->items[hash] = value;
	//printf("%d\n", vetor->items[hash]);	
	bucket *bkt = hashTableInit(key, value);
	printf("%d\n", bkt[hash].hashTable->chain->items[0]);




	
	freeHashTable(bkt, hash);
	freeVector(temp);
	return 0;
}
