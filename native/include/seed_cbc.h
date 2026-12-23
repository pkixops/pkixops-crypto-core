/* SEED-CBC + PKCS7 패딩 — seed.c의 ECB 1블록 연산 위에 쌓은 일반 모드 구현.
 * (이 레이어는 KISA/OpenSSL 코드와 무관한, 표준 CBC/PKCS7 알고리즘의 통상적인 구현이다.) */
#ifndef PKIXOPS_SEED_CBC_H
#define PKIXOPS_SEED_CBC_H

#include <stddef.h>
#include "seed.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * CBC+PKCS7로 암호화한다.
 * out 버퍼는 최소 (in_len - (in_len % 16) + 16)바이트, 즉 다음 16의 배수여야 한다.
 * 반환값: 실제로 쓴 암호문 길이(바이트). 실패 시 0.
 */
size_t seed_cbc_pkcs7_encrypt(const unsigned char key[SEED_KEY_LENGTH],
                               const unsigned char iv[SEED_BLOCK_SIZE],
                               const unsigned char *in, size_t in_len,
                               unsigned char *out);

/**
 * CBC+PKCS7로 복호화한다. out 버퍼는 최소 in_len 바이트면 충분하다(패딩 제거로 줄어들기만 한다).
 * 반환값: 패딩을 뗀 평문 길이. 입력이 16의 배수가 아니거나 패딩이 잘못됐으면 (size_t)-1.
 */
size_t seed_cbc_pkcs7_decrypt(const unsigned char key[SEED_KEY_LENGTH],
                               const unsigned char iv[SEED_BLOCK_SIZE],
                               const unsigned char *in, size_t in_len,
                               unsigned char *out);

/** 암호화 결과 버퍼에 필요한 최대 길이를 계산한다(패딩 포함). */
size_t seed_cbc_pkcs7_encrypted_length(size_t plaintext_len);

#ifdef __cplusplus
}
#endif

#endif /* PKIXOPS_SEED_CBC_H */
