#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define VECTOR_IMPLEMENTATION
#include "vector.h"

#define ARRAY_LENGTH(x) (sizeof(x) / sizeof((x)[0]))


enum {
	//tamanho da hash, vai ser nosso modulo da função de hash polinomial
	BUCKET = 10,
	//vai ser nossa base da função de hash polinomial
	PRIMUS = 31,
};


//função para converter um array de chars para um vetor de valore ASCII equivalentes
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
int calculateHash(vector *chars){
	int hash = 0;
	int temp = 0; 
	//calculamos o hash caractere por caractere, ao inves de calcular as potencias gigantes
	for(int i = 0; i < chars->length; i++){
		temp = ( (PRIMUS*hash) + chars->items[i]);
		hash = temp % BUCKET;
		printf("\n temp: %d  hash: %d \n", temp, hash);
	}
	printf("\n %d \n", temp);
	hash = temp % BUCKET;
	//hash = temp;
	return hash;
}

/*int calculateHash2(vector *chars){
	int hash = 0;
	int temp = 0; 
	for(int i = 0; i < chars->length; i++)
		temp =  (temp*PRIMUS) + chars->items[i];
	
	hash = temp % BUCKET;
	//hash = temp;
	return hash;
}*/

int main(void){
		
	vector *vetor = initVector(BUCKET);
	char *teste = "hello";
	
	charToAscii(teste, vetor);

	//for(int i = 0; i < 5; i++)
	//	printf("%d ", vetor->items[i]);

	int hash = calculateHash(vetor);

	printf("\n hash: %d \n",hash);  

	freeVector(vetor);

	return 0;
}
