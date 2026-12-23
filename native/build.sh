#!/usr/bin/env bash
# macOS/Linux 공용 — CMake로 seedcore를 빌드하고, 현재 플랫폼의 target/classes/native/<os>-<arch>/ 로 복사한다.
set -euo pipefail

NATIVE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$NATIVE_DIR")"
BUILD_DIR="$NATIVE_DIR/build"
OUT_BASE="$PROJECT_DIR/target/classes/native"

case "$(uname -s)" in
  Darwin) OS_NAME="macos"; LIB_FILE="libseedcore.dylib" ;;
  Linux)  OS_NAME="linux"; LIB_FILE="libseedcore.so" ;;
  *) echo "지원하지 않는 OS: $(uname -s)" >&2; exit 1 ;;
esac

case "$(uname -m)" in
  x86_64|amd64) ARCH="x86_64" ;;
  arm64|aarch64) ARCH="aarch64" ;;
  *) echo "지원하지 않는 아키텍처: $(uname -m)" >&2; exit 1 ;;
esac

OUT_DIR="$OUT_BASE/${OS_NAME}-${ARCH}"
mkdir -p "$BUILD_DIR" "$OUT_DIR"

cmake -S "$NATIVE_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --config Release

cp "$BUILD_DIR/$LIB_FILE" "$OUT_DIR/$LIB_FILE"
echo "네이티브 라이브러리 생성: $OUT_DIR/$LIB_FILE"
