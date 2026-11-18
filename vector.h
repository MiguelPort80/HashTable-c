#ifndef VECTOR_H

#define VECTOR_H

#include <stdio.h>
#include <stdlib.h>


typedef struct{
	int length;
	int capacity;
	int *items;
}vector;


//libera de forma segura nosso vetor e os items
void freeVector(vector *vt);

//inicializa nosso vetor
vector *initVector(int capacity);

//insere um elemento no final da lista
int pushVector(vector *vt, int value);

//deleta o ultimo elemento
int popVector(vector *vt);

//acessa um elemento informando o valor
int accessValue(vector *vt, int value);

//acessa um elemento informando a index
int accessIndex(vector *vt, int index);

#ifdef VECTOR_IMPLEMENTATION
//libera de forma segura nosso vetor e os items
void freeVector(vector *vt){
	if( vt != NULL) {
		free(vt->items);
		free(vt);
	}else{
		free(vt);
	}
}

//inicializa nosso vetor
vector *initVector(int capacity){

	vector *v1 = malloc(sizeof(vector));

	if(v1 == NULL){
		printf("malloc: ");
		freeVector(v1);
		exit(1);	
	}

	v1->capacity = capacity;
	v1->length = 0;	
	v1->items = (int *) malloc(capacity * sizeof(int));

	if(v1->items == NULL){
		printf("malloc: ");
		freeVector(v1);
		exit(1);	
	}
	return v1;
}

//insere um elemento no final da lista
int pushVector(vector *vt, int value){

	if(vt == NULL){
		printf("ERROR NULL VECTOR");
		return 1;
	}

	if(vt->capacity == vt->length){

		vt->capacity = vt->capacity * 2;	
		//vt->items = (int *) realloc(vt->items, (vt->capacity  * sizeof(int)) );
		//variavel temporaria para o caso de a reallocação não funcionar, não perdermos o vetor antigo
		int *temp = realloc(vt->items, (vt->capacity  * sizeof(int)) );


		if(temp == NULL){
			printf("realloc: ");
			freeVector(vt);
			return 1;	
		}

		vt->items = temp;
	}

	vt->items[vt->length] = value;
	vt->length++;
	return 0;
}

//deleta o ultimo elemento
int popVector(vector *vt){
	if(vt == NULL){
		printf("ERROR NULL VECTOR");
		return 1;
	}
	if(vt->length > 0){
		vt->length--;
	}else{
		return 1;
	}
	return 0;
}

//acessa um elemento informando o valor
int accessValue(vector *vt ,int value){
	if(vt == NULL){
		printf("ERROR NULL VECTOR");
		return 1;
	}else{
		for(int i = 0; i <= vt->length; i++){
			if(vt->items[i] == value){
				return vt->items[i];
			}	
		}
		printf("VALUE NOT FOUND");
		return 1;
	}
	return 0;	
}

//acessa um elemento informando a index
int accessIndex(vector *vt ,int index){
	if(vt == NULL){
		printf("ERROR NULL VECTOR");
		return 1;
	}else{
		for(int i = 0; i <= vt->length; i++){
			if(i == index){
				return vt->items[i];
			}	
		}
		printf("INDEX NOT FOUND");
		return 1;
	}
	return 0;	
}

#endif
#endif
