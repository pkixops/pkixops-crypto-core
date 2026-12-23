#include "seed_cbc.h"
#include <string.h>

size_t seed_cbc_pkcs7_encrypted_length(size_t plaintext_len) {
    return plaintext_len - (plaintext_len % SEED_BLOCK_SIZE) + SEED_BLOCK_SIZE;
}

size_t seed_cbc_pkcs7_encrypt(const unsigned char key[SEED_KEY_LENGTH],
                               const unsigned char iv[SEED_BLOCK_SIZE],
                               const unsigned char *in, size_t in_len,
                               unsigned char *out) {
    seed_key_schedule ks;
    unsigned char prev[SEED_BLOCK_SIZE];
    unsigned char block[SEED_BLOCK_SIZE];
    size_t padded_len = seed_cbc_pkcs7_encrypted_length(in_len);
    unsigned char pad_value = (unsigned char) (padded_len - in_len);
    size_t i, off = 0;

    seed_set_key(key, &ks);
    memcpy(prev, iv, SEED_BLOCK_SIZE);

    while (off + SEED_BLOCK_SIZE <= padded_len) {
        size_t remaining = in_len - off;
        if (remaining >= SEED_BLOCK_SIZE) {
            memcpy(block, in + off, SEED_BLOCK_SIZE);
        } else {
            /* 마지막 블록: 남은 평문 + PKCS7 패딩(패딩 바이트 값 = 채운 길이) */
            memcpy(block, in + off, remaining);
            memset(block + remaining, pad_value, SEED_BLOCK_SIZE - remaining);
        }
        for (i = 0; i < SEED_BLOCK_SIZE; i++) {
            block[i] ^= prev[i];
        }
        seed_encrypt_block(block, out + off, &ks);
        memcpy(prev, out + off, SEED_BLOCK_SIZE);
        off += SEED_BLOCK_SIZE;
    }
    return padded_len;
}

size_t seed_cbc_pkcs7_decrypt(const unsigned char key[SEED_KEY_LENGTH],
                               const unsigned char iv[SEED_BLOCK_SIZE],
                               const unsigned char *in, size_t in_len,
                               unsigned char *out) {
    seed_key_schedule ks;
    unsigned char prev[SEED_BLOCK_SIZE];
    unsigned char block[SEED_BLOCK_SIZE];
    size_t i, off = 0;
    unsigned char pad_value;

    if (in_len == 0 || in_len % SEED_BLOCK_SIZE != 0) {
        return (size_t) -1;
    }

    seed_set_key(key, &ks);
    memcpy(prev, iv, SEED_BLOCK_SIZE);

    for (off = 0; off < in_len; off += SEED_BLOCK_SIZE) {
        seed_decrypt_block(in + off, block, &ks);
        for (i = 0; i < SEED_BLOCK_SIZE; i++) {
            block[i] ^= prev[i];
        }
        memcpy(prev, in + off, SEED_BLOCK_SIZE);
        memcpy(out + off, block, SEED_BLOCK_SIZE);
    }

    pad_value = out[in_len - 1];
    if (pad_value == 0 || pad_value > SEED_BLOCK_SIZE) {
        return (size_t) -1;
    }
    for (i = 0; i < pad_value; i++) {
        if (out[in_len - 1 - i] != pad_value) {
            return (size_t) -1;
        }
    }
    return in_len - pad_value;
}
