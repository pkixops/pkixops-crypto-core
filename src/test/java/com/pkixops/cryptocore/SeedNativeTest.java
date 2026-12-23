package com.pkixops.cryptocore;

import java.util.HexFormat;

import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

class SeedNativeTest {

    private static final byte[] KEY = HexFormat.of().parseHex("000102030405060708090a0b0c0d0e0f");
    private static final byte[] IV = HexFormat.of().parseHex("0102030405060708090a0b0c0d0e0f00");

    @Test
    void encryptThenDecryptReturnsOriginalPlaintext() {
        byte[] plaintext = "hello seed native jni cross platform!".getBytes();

        byte[] cipherText = SeedNative.encryptCbcPkcs7(KEY, IV, plaintext);
        byte[] decrypted = SeedNative.decryptCbcPkcs7(KEY, IV, cipherText);

        assertArrayEquals(plaintext, decrypted);
    }

    @Test
    void matchesBouncyCastleReferenceCiphertext() {
        // javax.crypto Cipher.getInstance("SEED/CBC/PKCS7Padding", "BC")로 같은 key/iv/plaintext에
        // 대해 직접 뽑아 검증한 값 — pkixops-crypto-sample이 쓰는 BouncyCastle 구현과 바이트 단위로 일치한다.
        byte[] plaintext = "hello seed native jni cross platform!".getBytes();
        byte[] expected = HexFormat.of().parseHex(
                "2a232e90f308a5bde840bc292fb6e8caaa63c7e0363d3045cf1143c0b83d4892b54f90c67bb2d40d9e52c65cceb97327");

        byte[] cipherText = SeedNative.encryptCbcPkcs7(KEY, IV, plaintext);

        assertArrayEquals(expected, cipherText);
    }

    @Test
    void tamperedCiphertextIsRejected() {
        byte[] plaintext = "another message".getBytes();
        byte[] cipherText = SeedNative.encryptCbcPkcs7(KEY, IV, plaintext);
        cipherText[cipherText.length - 1] ^= 0x01;

        assertThrows(IllegalArgumentException.class, () -> SeedNative.decryptCbcPkcs7(KEY, IV, cipherText));
    }

    @Test
    void wrongKeyLengthIsRejected() {
        byte[] badKey = new byte[8];
        byte[] plaintext = "x".getBytes();

        assertThrows(IllegalArgumentException.class, () -> SeedNative.encryptCbcPkcs7(badKey, IV, plaintext));
    }
}
