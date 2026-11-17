hash: hash.c 
	$(CC) -g -Wall -Wextra -fsanitize=address -pedantic -fno-omit-frame-pointer hash.c -o hash -lm
