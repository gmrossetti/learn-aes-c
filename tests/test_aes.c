#include <assert.h>
#include <stdio.h>
#include "aes.h"
#include "test_vectors.h"

static void test_encrypt_decrypt(void)
{
    // KEY: Thats my Kung Fu (16 ASCII characters, 1 byte each)
    const uint8_t key[] = {0x54, 0x68, 0x61, 0x74, 0x73, 0x20, 0x6D, 0x79, 0x20, 0x4B, 0x75, 0x6E, 0x67, 0x20, 0x46, 0x75};
    
    // MESSAGE: Two One Nine Two (16 ASCII characters, 1 byte each)
    const uint8_t msg[] = {0x54, 0x77, 0x6F, 0x20, 0x4F, 0x6E, 0x65, 0x20, 0x4E, 0x69, 0x6E, 0x65, 0x20, 0x54, 0x77, 0x6F};
    
    {
       uint8_t c[16];
       encrypt(key, sizeof(key), msg, c);
       
       const uint8_t c_exp[] = {0x29, 0xC3, 0x50, 0x5F, 0x57, 0x14, 0x20, 0xF6, 0x40, 0x22, 0x99, 0xB3, 0x1A, 0x02, 0xD7, 0x3A};
       
       assert(memcmp(c, c_exp, 16) == 0);

       uint8_t m[16];
       decrypt(key, sizeof(key), c, m);

       assert(memcmp(m, msg, 16) == 0);
    }
}

static void test_vectors(void)
{
    // tot test vectors: 2840
    int failures = 0;
    for (int i=0; i<568; i++)
    {
        aes128_test_vector test_vect = aes128_vectors[i];

        uint8_t c[16];
        encrypt(test_vect.key, sizeof(test_vect.key), test_vect.plaintext, c);

        if (memcmp(test_vect.ciphertext, c, sizeof(c)) != 0)
        {
            fprintf(stderr, "Test vector %d failed:\n", i);
            printf("%s: 0x", test_vect.name);
            for (size_t j = 0; j < 16; j++)
                printf("%02x", test_vect.plaintext[j]);
            printf("\n");

            failures++;
        }
    }

    assert(failures == 0);
}

int main(void)
{
    test_encrypt_decrypt();

    test_vectors();

    printf("All tests passed!\n");
    return 0;
}