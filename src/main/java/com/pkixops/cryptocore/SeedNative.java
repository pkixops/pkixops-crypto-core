package com.pkixops.cryptocore;

/**
 * SEED(KS X 1213)를 C로 구현하고 JNI로 호출하는 네이티브 래퍼 — CBC+PKCS7Padding.
 * pkixops-crypto-sample의 BouncyCastle SEED 구현과 같은 입력에 같은 결과를 낸다.
 */
public final class SeedNative {

    static {
        NativeLoader.load("seedcore");
    }

    private SeedNative() {
    }

    /**
     * @param key 16바이트 SEED 키
     * @param iv  16바이트 초기화 벡터
     * @param plainText 암호화할 평문(길이 제한 없음, 내부에서 PKCS7 패딩)
     * @return 암호문(항상 16의 배수 길이)
     */
    public static native byte[] encryptCbcPkcs7(byte[] key, byte[] iv, byte[] plainText);

    /**
     * @param key 16바이트 SEED 키
     * @param iv  16바이트 초기화 벡터
     * @param cipherText encryptCbcPkcs7로 만든 암호문(16의 배수 길이여야 함)
     * @return 패딩을 뗀 평문
     * @throws IllegalArgumentException 키/IV 길이가 잘못됐거나 패딩 검증에 실패한 경우
     */
    public static native byte[] decryptCbcPkcs7(byte[] key, byte[] iv, byte[] cipherText);
}
