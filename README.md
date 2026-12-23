# pkixops-crypto-core

A native library that implements the SEED (KS X 1213 / RFC 4269) 128-bit block cipher in C and
wraps it for Java via JNI. It produces byte-for-byte identical output to
[pkixops-crypto-sample](https://github.com/pkixops/pkixops-crypto-sample)'s BouncyCastle SEED
implementation for the same input — a sample that implements the same algorithm in JDK/BouncyCastle/
native C and compares them.

It bundles native binaries for unix/linux/mac/windows inside the jar, and at runtime extracts
only the one matching `os.name`/`os.arch` (the same pattern used by JNA, netty-tcnative,
sqlite-jdbc, and similar libraries).

## Layout
| Path | Contents |
|---|---|
| `native/include/seed.h`, `native/src/seed.c` | SEED ECB single-block encrypt/decrypt. The S-box and key-schedule constants are carried over as-is from OpenSSL's `crypto/seed/seed.c` (code KISA contributed to OpenSSL) — the original copyright notice is kept intact in the file |
| `native/include/seed_cbc.h`, `native/src/seed_cbc.c` | CBC + PKCS7Padding (a standard block-cipher mode of operation, ordinary implementation) |
| `native/src/jni_bridge.c` | JNI entry points (`Java_com_pkixops_cryptocore_SeedNative_*`) |
| `native/CMakeLists.txt`, `native/build.sh`, `native/build.cmd` | CMake build + copy to `target/classes/native/<os>-<arch>/` for the current platform |
| `src/main/java/.../SeedNative.java` | Public API: `encryptCbcPkcs7` / `decryptCbcPkcs7` |
| `src/main/java/.../NativeLoader.java` | Finds the right native library for the OS inside the jar, extracts it, and calls `System.load()` |
| `.github/workflows/build.yml` | Matrix build across linux-x86_64 · linux-aarch64 · macos-x86_64 · macos-aarch64 · windows-x86_64, then assembles one combined jar |

## Requirements
- Java 17 or later, CMake 3.15 or later, a C compiler (macOS: Xcode Command Line Tools, Linux: gcc/clang, Windows: MSVC or MinGW)
- No Maven installation needed (uses the bundled Maven Wrapper)

## Build / test
```bash
# macOS / Linux — builds the native library for the current platform and runs the tests
./mvnw test

# Windows
mvnw.cmd test
```
Running `mvn test` (or `package`) automatically invokes `native/build.sh` (or `.cmd`) during the
`generate-resources` phase, which builds the native library with CMake into
`target/classes/native/<os>-<arch>/`. **Only the binary for the OS/architecture you're currently
running on** gets built — there's no cross-compilation. The jar containing binaries for every OS is
assembled by GitHub Actions from the builds on all 5 OS runners (see CI below).

## Correctness verification
`SeedNativeTest` cross-validates three ways:
1. Encrypt → decrypt round-trips back to the original plaintext
2. The same key/IV/plaintext run directly through `Cipher.getInstance("SEED/CBC/PKCS7Padding", "BC")`
   (BouncyCastle — the exact implementation pkixops-crypto-sample uses) produces byte-for-byte
   identical output
3. A tampered ciphertext fails padding validation and throws `IllegalArgumentException`

## CI (cross-platform build)
On every push, `.github/workflows/build.yml`:
1. **build-native** — runs `mvn test` on 5 OS runners (ubuntu-latest, ubuntu-24.04-arm, macos-15-intel,
   macos-15, windows-latest), building and testing the native library for each platform, then uploads
   each as an artifact.
2. **assemble** — downloads all 5 artifacts, merges them under `src/main/resources/native/`, then runs
   `mvn package` to produce a single jar containing all 5 platforms and uploads it as an artifact.

After the first push, check the Actions tab on the GitHub repo to confirm the run is actually green
(this needs to be checked by whoever created the repository — it wasn't monitored remotely via CLI).

## Using it from pkixops-crypto-sample
Take the assemble job's output (the jar in the `pkixops-crypto-core-all-platforms` artifact), install
it into your local Maven repository, or publish it to GitHub Packages, then add it as a regular
dependency in `pkixops-crypto-sample`'s `pom.xml`:
```xml
<dependency>
  <groupId>com.pkixops</groupId>
  <artifactId>crypto-core</artifactId>
  <version>0.0.1-SNAPSHOT</version>
</dependency>
```

## License
The project as a whole is distributed under the [Apache License 2.0](LICENSE) (Copyright 2026 TaeHeun Lee).

However, the core SEED algorithm (S-box, key schedule) is code KISA contributed to the OpenSSL
project, so the original BSD-style copyright notice ("Copyright (c) 2007 KISA... Redistribution and
use... provided that the following conditions are met...") is kept intact in `seed.h`/`seed.c` — that
notice must not be removed when redistributing those files.
