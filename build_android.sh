#!/usr/bin/env bash
# Solo System - Android APK build (raylib 6.x + NDK + SDK build-tools)
# Használat: ./build_android.sh
# Opcionális változók: ANDROID_NDK, ANDROID_SDK, ANDROID_BUILD_TOOLS, RAYLIB_PATH,
#                      ANDROID_ABI (arm64-v8a), ANDROID_API (33), OUT_APK
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

ANDROID_API="${ANDROID_API:-33}"
ANDROID_ABI="${ANDROID_ABI:-arm64-v8a}"
BUILD_DIR="${BUILD_DIR:-$ROOT/build/android}"
OUT_APK="${OUT_APK:-$ROOT/SoloSystem.apk}"
RAYLIB_PATH="${RAYLIB_PATH:-$ROOT/../raylib}"

case "$ANDROID_ABI" in
    arm64-v8a)   CLANG_PREFIX="aarch64-linux-android";    LIBCXX_DIR="aarch64-linux-android" ;;
    armeabi-v7a) CLANG_PREFIX="armv7a-linux-androideabi";  LIBCXX_DIR="arm-linux-androideabi" ;;
    x86_64)      CLANG_PREFIX="x86_64-linux-android";      LIBCXX_DIR="x86_64-linux-android" ;;
    x86)         CLANG_PREFIX="i686-linux-android";        LIBCXX_DIR="i686-linux-android" ;;
    *) echo "Nem tamogatott ANDROID_ABI: $ANDROID_ABI" >&2; exit 1 ;;
esac

# --- NDK keresése ---
if [ -z "${ANDROID_NDK:-}" ]; then
    for cand in "${ANDROID_NDK_HOME:-}" \
        "/var/tmp/scp-build/scp-build/home/.buildozer/android/platform/android-ndk-r25b" \
        "$HOME"/Android/Sdk/ndk/* \
        /opt/android-sdk/ndk/* \
        /opt/android-ndk*; do
        if [ -n "$cand" ] && [ -x "$cand/toolchains/llvm/prebuilt/linux-x86_64/bin/${CLANG_PREFIX}${ANDROID_API}-clang++" ]; then
            ANDROID_NDK="$cand"
            break
        fi
    done
fi
if [ -z "${ANDROID_NDK:-}" ] || [ ! -d "$ANDROID_NDK" ]; then
    echo "HIBA: nem található az Android NDK. Állítsd be: ANDROID_NDK=/útvonal/android-ndk" >&2
    exit 1
fi
TOOLCHAIN="$ANDROID_NDK/toolchains/llvm/prebuilt/linux-x86_64"
CXX="$TOOLCHAIN/bin/${CLANG_PREFIX}${ANDROID_API}-clang++"
if [ ! -x "$CXX" ]; then
    echo "HIBA: hiányzó fordító: $CXX" >&2
    exit 1
fi

# --- SDK / android.jar / build-tools keresése ---
SDK_CANDIDATES=(
    "${ANDROID_SDK:-}" "${ANDROID_HOME:-}"
    "/var/tmp/scp-build/scp-build/home/.buildozer/android/platform/android-sdk"
    "/opt/android-studio" "/opt/android-sdk" "$HOME/Android/Sdk"
)

find_android_jar() {
    local sdk
    for sdk in "${SDK_CANDIDATES[@]}"; do
        [ -n "$sdk" ] || continue
        if [ -f "$sdk/platforms/android-${ANDROID_API}/android.jar" ]; then
            echo "$sdk/platforms/android-${ANDROID_API}/android.jar"
            return 0
        fi
    done
    for sdk in "${SDK_CANDIDATES[@]}"; do
        [ -n "$sdk" ] || continue
        local jar
        jar=$(ls -1 "$sdk"/platforms/android-*/android.jar 2>/dev/null | sort -V | tail -1 || true)
        if [ -n "$jar" ]; then
            echo "$jar"
            return 0
        fi
    done
    return 1
}

find_build_tools() {
    local dir
    for dir in "${ANDROID_BUILD_TOOLS:-}" \
        "/opt/android-studio/build-tools" \
        "${ANDROID_SDK:-}" "${ANDROID_HOME:-}" \
        "/opt/android-sdk" \
        "/var/tmp/scp-build/scp-build/home/.buildozer/android/platform/android-sdk" \
        "$HOME/Android/Sdk"; do
        [ -n "$dir" ] || continue
        if [ -x "$dir/aapt2" ] && [ -x "$dir/zipalign" ] && [ -x "$dir/apksigner" ]; then
            echo "$dir"
            return 0
        fi
        local bt
        bt=$(ls -1d "$dir"/build-tools/* 2>/dev/null | sort -V | tail -1 || true)
        if [ -n "$bt" ] && [ -x "$bt/aapt2" ] && [ -x "$bt/zipalign" ] && [ -x "$bt/apksigner" ]; then
            echo "$bt"
            return 0
        fi
    done
    return 1
}

ANDROID_JAR="$(find_android_jar)" || { echo "HIBA: nem található android.jar (platforms/android-${ANDROID_API})." >&2; exit 1; }
BUILD_TOOLS="$(find_build_tools)" || { echo "HIBA: nem található Android build-tools (aapt2, zipalign, apksigner)." >&2; exit 1; }
AAPT2="$BUILD_TOOLS/aapt2"
ZIPALIGN="$BUILD_TOOLS/zipalign"
APKSIGNER="$BUILD_TOOLS/apksigner"

if [ ! -f "$RAYLIB_PATH/src/raylib.h" ] || [ ! -f "$RAYLIB_PATH/CMakeLists.txt" ]; then
    echo "HIBA: nem található a raylib forrás: $RAYLIB_PATH" >&2
    echo "      Állítsd be: RAYLIB_PATH=/útvonal/raylib" >&2
    exit 1
fi

echo "NDK:         $ANDROID_NDK"
echo "android.jar: $ANDROID_JAR"
echo "build-tools: $BUILD_TOOLS"
echo "raylib:      $RAYLIB_PATH"
echo "ABI / API:   $ANDROID_ABI / $ANDROID_API"

mkdir -p "$BUILD_DIR"

# --- 1. raylib statikus könyvtár Androidra ---
RAYLIB_BUILD="$BUILD_DIR/raylib-$ANDROID_ABI"
echo "==> raylib fordítása Androidra..."
cmake -S "$RAYLIB_PATH" -B "$RAYLIB_BUILD" \
    -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" \
    -DANDROID_ABI="$ANDROID_ABI" \
    -DANDROID_PLATFORM="android-$ANDROID_API" \
    -DPLATFORM=Android \
    -DANDROID_NDK="$ANDROID_NDK" \
    -DBUILD_EXAMPLES=OFF \
    -DBUILD_SHARED_LIBS=OFF \
    -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$RAYLIB_BUILD" --target raylib -j"$(nproc)" >/dev/null

# --- 2. main.cpp -> libmain.so ---
echo "==> main.cpp fordítása és libmain.so linkelése..."
rm -rf "$BUILD_DIR/lib"
mkdir -p "$BUILD_DIR/lib/$ANDROID_ABI" "$BUILD_DIR/assets"
"$CXX" -std=c++17 -O2 -fPIC -DPLATFORM_ANDROID -D__ANDROID__ \
    -I"$ROOT" -I"$RAYLIB_PATH/src" \
    -c "$ROOT/main.cpp" -o "$BUILD_DIR/main.o"
"$CXX" -shared -o "$BUILD_DIR/lib/$ANDROID_ABI/libmain.so" "$BUILD_DIR/main.o" \
    "$RAYLIB_BUILD/raylib/libraylib.a" \
    -Wl,--wrap=fopen \
    -Wl,--exclude-libs,libatomic.a -Wl,--build-id \
    -Wl,-z,noexecstack -Wl,-z,relro -Wl,-z,now \
    -Wl,--warn-shared-textrel -Wl,--fatal-warnings \
    -u ANativeActivity_onCreate -Wl,-undefined,dynamic_lookup \
    -llog -landroid -lEGL -lGLESv2 -lOpenSLES -lm -ldl -lc

LIBCXX="$TOOLCHAIN/sysroot/usr/lib/$LIBCXX_DIR/libc++_shared.so"
if [ -f "$LIBCXX" ]; then
    cp -f "$LIBCXX" "$BUILD_DIR/lib/$ANDROID_ABI/"
fi

# --- 3. Assetek (adatfájlok, betűtípusok) ---
echo "==> Assetek másolása..."
for f in anime_archive.tsv anime_manga_1000.txt players.tsv dungeons.tsv items.tsv classes.tsv \
         DejaVuSans.ttf DejaVuSans-Bold.ttf server.txt; do
    cp -f "$ROOT/$f" "$BUILD_DIR/assets/$f"
done
if [ -f "$ROOT/users.tsv" ]; then
    cp -f "$ROOT/users.tsv" "$BUILD_DIR/assets/users.tsv"
fi

# --- 4. Erőforrások + APK csomagolás ---
echo "==> APK csomagolása..."
rm -f "$BUILD_DIR/resources.zip" "$BUILD_DIR/base.apk" "$BUILD_DIR/unsigned.apk" \
      "$BUILD_DIR/aligned.apk" "$OUT_APK"
"$AAPT2" compile --dir "$ROOT/android/res" -o "$BUILD_DIR/resources.zip"
"$AAPT2" link -o "$BUILD_DIR/base.apk" \
    -I "$ANDROID_JAR" \
    --manifest "$ROOT/android/AndroidManifest.xml" \
    "$BUILD_DIR/resources.zip" \
    -A "$BUILD_DIR/assets" \
    --min-sdk-version 24 --target-sdk-version 33

cp -f "$BUILD_DIR/base.apk" "$BUILD_DIR/unsigned.apk"
python3 - "$BUILD_DIR/unsigned.apk" "$BUILD_DIR/lib" <<'PY'
import os, sys, zipfile
apk, libdir = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(apk, "a", zipfile.ZIP_STORED) as z:
    for abi in sorted(os.listdir(libdir)):
        d = os.path.join(libdir, abi)
        if not os.path.isdir(d):
            continue
        for fn in sorted(os.listdir(d)):
            z.write(os.path.join(d, fn), f"lib/{abi}/{fn}")
PY

"$ZIPALIGN" -f 4 "$BUILD_DIR/unsigned.apk" "$BUILD_DIR/aligned.apk"

KEYSTORE="$BUILD_DIR/debug.keystore"
if [ ! -f "$KEYSTORE" ]; then
    echo "==> Debug kulcstár generálása..."
    keytool -genkeypair -keystore "$KEYSTORE" -storepass android -keypass android \
        -alias systemkey -keyalg RSA -keysize 2048 -validity 10000 \
        -dname "CN=Solo System, O=Android, C=HU" >/dev/null 2>&1
fi

"$APKSIGNER" sign --ks "$KEYSTORE" --ks-key-alias systemkey \
    --ks-pass pass:android --key-pass pass:android \
    --out "$OUT_APK" "$BUILD_DIR/aligned.apk"

echo "==> Kész: $OUT_APK"
ls -lh "$OUT_APK"
