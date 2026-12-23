# pkixops-crypto-core

SEED(KS X 1213 / RFC 4269) 128bit 블록 암호를 C로 구현하고, JNI로 Java에서 쓸 수 있게 감싼 네이티브 라이브러리.
[pkixops-crypto-sample](https://github.com/pkixops/pkixops-crypto-sample)의 BouncyCastle SEED 구현과 같은 입력에
바이트 단위로 같은 결과를 낸다 — "같은 알고리즘을 JDK/BouncyCastle/네이티브 C로 각각 구현해 비교"하는 샘플이다.

unix/linux/mac/windows 네이티브 바이너리를 jar 안에 전부 번들하고, 실행 시 `os.name`/`os.arch`에 맞는 것만 꺼내 쓴다
(JNA·netty-tcnative·sqlite-jdbc 등이 쓰는 패턴).

## 구성
| 경로 | 내용 |
|---|---|
| `native/include/seed.h`, `native/src/seed.c` | SEED ECB 1블록 암·복호화. S-box·키 스케줄 상수는 OpenSSL `crypto/seed/seed.c`(KISA가 OpenSSL에 기고한 코드)를 그대로 옮겼다 — 원 저작권 고지를 파일에 유지했다 |
| `native/include/seed_cbc.h`, `native/src/seed_cbc.c` | CBC + PKCS7Padding (일반적인 블록암호 운용 모드, 통상 구현) |
| `native/src/jni_bridge.c` | JNI 진입점(`Java_com_pkixops_cryptocore_SeedNative_*`) |
| `native/CMakeLists.txt`, `native/build.sh`, `native/build.cmd` | CMake 빌드 + 현재 플랫폼의 `target/classes/native/<os>-<arch>/`로 복사 |
| `src/main/java/.../SeedNative.java` | 공개 API: `encryptCbcPkcs7` / `decryptCbcPkcs7` |
| `src/main/java/.../NativeLoader.java` | jar 안 네이티브 라이브러리를 OS별로 찾아 추출 후 `System.load()` |
| `.github/workflows/build.yml` | linux-x86_64·linux-aarch64·macos-x86_64·macos-aarch64·windows-x86_64 매트릭스 빌드 + 전체 묶은 jar 조립 |

## 요구 사항
- Java 17 이상, CMake 3.15 이상, C 컴파일러(macOS: Xcode Command Line Tools, Linux: gcc/clang, Windows: MSVC 또는 MinGW)
- Maven 설치는 필요 없음(포함된 Maven Wrapper 사용)

## 빌드 / 테스트
```bash
# macOS / Linux — 현재 플랫폼용 네이티브 라이브러리를 빌드하고 테스트까지 돈다
./mvnw test

# Windows
mvnw.cmd test
```
`mvn test`(또는 `package`)를 돌리면 `generate-resources` 단계에서 자동으로 `native/build.sh`(또는 `.cmd`)가
CMake로 네이티브 라이브러리를 빌드해 `target/classes/native/<os>-<arch>/`에 넣는다. **딱 지금 돌리는 OS/아키텍처
것만** 만들어진다 — 크로스 컴파일은 하지 않는다. 다른 OS 바이너리까지 전부 들어간 jar은 GitHub Actions가
5개 OS 러너에서 각각 빌드한 걸 모아 조립한다(아래 CI 참고).

## 정확성 검증
`SeedNativeTest`가 세 가지로 교차 검증한다:
1. 암호화 → 복호화 왕복이 원문과 같은지
2. 같은 key/IV/평문을 `Cipher.getInstance("SEED/CBC/PKCS7Padding", "BC")`(BouncyCastle, pkixops-crypto-sample이
   쓰는 바로 그 구현)로 직접 돌려서 뽑은 값과 바이트 단위로 일치하는지
3. 암호문이 변조됐을 때 패딩 검증에 걸려 `IllegalArgumentException`이 나는지

## CI (크로스플랫폼 빌드)
`.github/workflows/build.yml`이 push마다:
1. **build-native** — 5개 OS 러너(ubuntu-latest, ubuntu-24.04-arm, macos-13, macos-14, windows-latest)에서
   각각 `mvn test`를 돌려 그 플랫폼 네이티브 라이브러리를 만들고 테스트까지 통과시킨 뒤 아티팩트로 올린다.
2. **assemble** — 5개 아티팩트를 전부 받아 `src/main/resources/native/` 밑에 모은 뒤 `mvn package`로
   5개 플랫폼이 다 들어간 jar 하나를 만들어 아티팩트로 올린다.

최초 push 후에는 GitHub 저장소의 Actions 탭에서 실제로 초록불이 뜨는지 확인 필요(이 리포지토리를 만든 쪽에서
직접 보셔야 합니다 — CLI로 원격 모니터링은 하지 않았습니다).

## pkixops-crypto-sample에서 쓰는 법
CI의 assemble 산출물(`pkixops-crypto-core-all-platforms` 아티팩트의 jar)을 받아 로컬 Maven 저장소에 설치하거나,
GitHub Packages에 배포한 뒤 `pkixops-crypto-sample`의 `pom.xml`에 일반 의존성으로 추가한다:
```xml
<dependency>
  <groupId>com.pkixops</groupId>
  <artifactId>crypto-core</artifactId>
  <version>0.0.1-SNAPSHOT</version>
</dependency>
```

## 라이선스
프로젝트 전체는 [Apache License 2.0](LICENSE)(Copyright 2026 TaeHeun Lee)로 배포한다.

다만 SEED 알고리즘 본체(S-box·키 스케줄)는 KISA가 OpenSSL 프로젝트에 기고한 코드를 가져온 것이라, 원 코드의
BSD 스타일 저작권 고지("Copyright (c) 2007 KISA... Redistribution and use... provided that the following
conditions are met...")를 `seed.h`/`seed.c`에 그대로 남겨뒀다 — 이 파일들을 다시 배포할 때도 그 고지를 지워서는
안 된다.
