package com.pkixops.cryptocore;

import java.io.IOException;
import java.io.InputStream;
import java.io.UncheckedIOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.util.Locale;

/**
 * jar 안에 묶인 플랫폼별 네이티브 라이브러리(.so/.dylib/.dll)를 os.name·os.arch로
 * 찾아서 임시 파일로 꺼낸 뒤 System.load() 한다 — JNA·netty-tcnative 등이 쓰는
 * "jar에 전부 번들, 런타임에 맞는 것만 추출" 패턴.
 */
final class NativeLoader {

    private NativeLoader() {
    }

    static synchronized void load(String libraryBaseName) {
        String platformDir = platformDirectory();
        String fileName = libraryFileName(libraryBaseName);
        String resourcePath = "/native/" + platformDir + "/" + fileName;

        try (InputStream in = NativeLoader.class.getResourceAsStream(resourcePath)) {
            if (in == null) {
                throw new UnsatisfiedLinkError(
                        "번들된 네이티브 라이브러리를 찾을 수 없습니다: " + resourcePath
                                + " (os.name=" + System.getProperty("os.name")
                                + ", os.arch=" + System.getProperty("os.arch") + ")");
            }
            Path tempDir = Files.createTempDirectory("pkixops-crypto-core-");
            tempDir.toFile().deleteOnExit();
            Path tempFile = tempDir.resolve(fileName);
            Files.copy(in, tempFile, StandardCopyOption.REPLACE_EXISTING);
            tempFile.toFile().deleteOnExit();
            System.load(tempFile.toAbsolutePath().toString());
        } catch (IOException e) {
            throw new UncheckedIOException("네이티브 라이브러리를 추출하지 못했습니다: " + resourcePath, e);
        }
    }

    private static String platformDirectory() {
        String os = System.getProperty("os.name", "").toLowerCase(Locale.ROOT);
        String arch = normalizeArch(System.getProperty("os.arch", ""));
        String osName;
        if (os.contains("win")) {
            osName = "windows";
        } else if (os.contains("mac") || os.contains("darwin")) {
            osName = "macos";
        } else if (os.contains("nux") || os.contains("nix") || os.contains("aix")) {
            osName = "linux";
        } else {
            throw new UnsatisfiedLinkError("지원하지 않는 OS입니다: " + os);
        }
        return osName + "-" + arch;
    }

    private static String normalizeArch(String arch) {
        String a = arch.toLowerCase(Locale.ROOT);
        if (a.equals("x86_64") || a.equals("amd64") || a.equals("x64")) {
            return "x86_64";
        }
        if (a.equals("aarch64") || a.equals("arm64")) {
            return "aarch64";
        }
        throw new UnsatisfiedLinkError("지원하지 않는 아키텍처입니다: " + arch);
    }

    private static String libraryFileName(String baseName) {
        String os = System.getProperty("os.name", "").toLowerCase(Locale.ROOT);
        if (os.contains("win")) {
            return baseName + ".dll";
        }
        if (os.contains("mac") || os.contains("darwin")) {
            return "lib" + baseName + ".dylib";
        }
        return "lib" + baseName + ".so";
    }
}
