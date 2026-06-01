#include <stdio.h>
#include <string.h>
#include "Rijndael.h"

int main(void)
{
	uint8_t key[16] = {0};
	uint8_t block[16];

	memcpy(block, "0123456789abcdef", 16);
	key[0] = 0x2b;

	if (aes_encrypt_ecb(AES_CYPHER_128, block, 16, key) != 0) {
		printf("aes_encrypt_ecb failed\n");
		return 1;
	}

	printf("AES-128-ECB ciphertext: ");
	for (int i = 0; i < 16; i++) {
		printf("%02x", block[i]);
	}
	printf("\n");

	if (aes_decrypt_ecb(AES_CYPHER_128, block, 16, key) != 0) {
		printf("aes_decrypt_ecb failed\n");
		return 1;
	}

	printf("AES round-trip plaintext: %.16s\n", block);
	return 0;
}
