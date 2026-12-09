#include <stdio.h>

#define HASH_IMPLEMENTATION
#include "hash.h"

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
