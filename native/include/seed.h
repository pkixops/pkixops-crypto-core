/*
 * SEED (KS X 1213 / RFC 4269) 128-bit block cipher — core ECB primitive.
 *
 * 알고리즘 본체(S-box, 키 스케줄, 라운드 함수)는 OpenSSL의
 * crypto/seed/seed.c (KISA가 OpenSSL 프로젝트에 기고한 코드)를 참고해
 * 독립적인 형태로 옮겼다. 아래 원 저작권 고지를 그대로 유지한다.
 *
 * Copyright (c) 2007 KISA(Korea Information Security Agency). All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Neither the name of author nor the names of its contributors may
 *    be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
#ifndef PKIXOPS_SEED_H
#define PKIXOPS_SEED_H

#ifdef __cplusplus
extern "C" {
#endif

#define SEED_BLOCK_SIZE 16
#define SEED_KEY_LENGTH 16
#define SEED_ROUNDS 16

typedef struct {
    unsigned int round_key[SEED_ROUNDS * 2];
} seed_key_schedule;

/** 128bit(16byte) 키로 라운드 키 16쌍을 만든다. */
void seed_set_key(const unsigned char key[SEED_KEY_LENGTH], seed_key_schedule *ks);

/** 블록 하나(16byte)를 암호화한다(ECB 1블록 — 모드는 상위 레이어에서 구성). */
void seed_encrypt_block(const unsigned char in[SEED_BLOCK_SIZE],
                         unsigned char out[SEED_BLOCK_SIZE],
                         const seed_key_schedule *ks);

/** 블록 하나(16byte)를 복호화한다. */
void seed_decrypt_block(const unsigned char in[SEED_BLOCK_SIZE],
                         unsigned char out[SEED_BLOCK_SIZE],
                         const seed_key_schedule *ks);

#ifdef __cplusplus
}
#endif

#endif /* PKIXOPS_SEED_H */
