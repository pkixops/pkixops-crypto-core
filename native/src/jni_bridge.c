/* JNI 진입점 — com.pkixops.cryptocore.SeedNative의 native 메서드 구현. */
#include <jni.h>
#include <stdlib.h>
#include "seed_cbc.h"

static void throw_iae(JNIEnv *env, const char *msg) {
    jclass cls = (*env)->FindClass(env, "java/lang/IllegalArgumentException");
    if (cls != NULL) {
        (*env)->ThrowNew(env, cls, msg);
    }
}

JNIEXPORT jbyteArray JNICALL Java_com_pkixops_cryptocore_SeedNative_encryptCbcPkcs7(
        JNIEnv *env, jclass clazz, jbyteArray keyArr, jbyteArray ivArr, jbyteArray ptArr) {
    (void) clazz;

    if (keyArr == NULL || ivArr == NULL || ptArr == NULL) {
        throw_iae(env, "key/iv/plaintext must not be null");
        return NULL;
    }
    if ((*env)->GetArrayLength(env, keyArr) != SEED_KEY_LENGTH) {
        throw_iae(env, "SEED key must be 16 bytes");
        return NULL;
    }
    if ((*env)->GetArrayLength(env, ivArr) != SEED_BLOCK_SIZE) {
        throw_iae(env, "SEED IV must be 16 bytes");
        return NULL;
    }

    jsize pt_len = (*env)->GetArrayLength(env, ptArr);
    size_t out_len = seed_cbc_pkcs7_encrypted_length((size_t) pt_len);
    unsigned char *out_buf = (unsigned char *) malloc(out_len);
    if (out_buf == NULL) {
        throw_iae(env, "out of memory");
        return NULL;
    }

    jbyte *key = (*env)->GetByteArrayElements(env, keyArr, NULL);
    jbyte *iv = (*env)->GetByteArrayElements(env, ivArr, NULL);
    jbyte *pt = (*env)->GetByteArrayElements(env, ptArr, NULL);

    seed_cbc_pkcs7_encrypt((const unsigned char *) key, (const unsigned char *) iv,
                           (const unsigned char *) pt, (size_t) pt_len, out_buf);

    (*env)->ReleaseByteArrayElements(env, keyArr, key, JNI_ABORT);
    (*env)->ReleaseByteArrayElements(env, ivArr, iv, JNI_ABORT);
    (*env)->ReleaseByteArrayElements(env, ptArr, pt, JNI_ABORT);

    jbyteArray result = (*env)->NewByteArray(env, (jsize) out_len);
    (*env)->SetByteArrayRegion(env, result, 0, (jsize) out_len, (const jbyte *) out_buf);
    free(out_buf);
    return result;
}

JNIEXPORT jbyteArray JNICALL Java_com_pkixops_cryptocore_SeedNative_decryptCbcPkcs7(
        JNIEnv *env, jclass clazz, jbyteArray keyArr, jbyteArray ivArr, jbyteArray ctArr) {
    (void) clazz;

    if (keyArr == NULL || ivArr == NULL || ctArr == NULL) {
        throw_iae(env, "key/iv/ciphertext must not be null");
        return NULL;
    }
    if ((*env)->GetArrayLength(env, keyArr) != SEED_KEY_LENGTH) {
        throw_iae(env, "SEED key must be 16 bytes");
        return NULL;
    }
    if ((*env)->GetArrayLength(env, ivArr) != SEED_BLOCK_SIZE) {
        throw_iae(env, "SEED IV must be 16 bytes");
        return NULL;
    }

    jsize ct_len = (*env)->GetArrayLength(env, ctArr);
    unsigned char *out_buf = (unsigned char *) malloc((size_t) ct_len > 0 ? (size_t) ct_len : 1);
    if (out_buf == NULL) {
        throw_iae(env, "out of memory");
        return NULL;
    }

    jbyte *key = (*env)->GetByteArrayElements(env, keyArr, NULL);
    jbyte *iv = (*env)->GetByteArrayElements(env, ivArr, NULL);
    jbyte *ct = (*env)->GetByteArrayElements(env, ctArr, NULL);

    size_t plain_len = seed_cbc_pkcs7_decrypt((const unsigned char *) key, (const unsigned char *) iv,
                                               (const unsigned char *) ct, (size_t) ct_len, out_buf);

    (*env)->ReleaseByteArrayElements(env, keyArr, key, JNI_ABORT);
    (*env)->ReleaseByteArrayElements(env, ivArr, iv, JNI_ABORT);
    (*env)->ReleaseByteArrayElements(env, ctArr, ct, JNI_ABORT);

    if (plain_len == (size_t) -1) {
        free(out_buf);
        throw_iae(env, "bad SEED ciphertext length or PKCS7 padding");
        return NULL;
    }

    jbyteArray result = (*env)->NewByteArray(env, (jsize) plain_len);
    (*env)->SetByteArrayRegion(env, result, 0, (jsize) plain_len, (const jbyte *) out_buf);
    free(out_buf);
    return result;
}
