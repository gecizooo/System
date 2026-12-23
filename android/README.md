# Android APK build

A projekt Androidra (`arm64-v8a`) a gyökérkönyvtárban lévő `build_android.sh` scripttel fordítható.
A script a raylib 6.x-et CMake + NDK toolchain segítségével statikus könyvtárként fordítja,
majd `libmain.so`-t készít, összecsomagolja az asseteket és aláírt APK-t állít elő.

## Szükséges eszközök

- Android NDK (r25b vagy újabb, `ANDROID_NDK` / `ANDROID_NDK_HOME`)
- Android SDK: `platforms/android-33/android.jar` (vagy újabb) és `build-tools` (`aapt2`, `apksigner`, `zipalign`)
- `cmake`, `ninja` vagy `make`, `python3`, `keytool` (JDK)
- raylib forrás (ebben a gépen: `../raylib`, vagy `RAYLIB_PATH` változóval)

A script automatikusan keresi az NDK-t, az SDK-t és a raylibet az alábbi helyeken:
`/var/tmp/scp-build/.../android-ndk-r25b`, `/var/tmp/scp-build/.../android-sdk`,
`/opt/android-studio`, `$HOME/Android/Sdk`, `../raylib`.
Ha máshol vannak, állítsd be a változókat:

```bash
ANDROID_NDK=/útvonal/android-ndk \
ANDROID_SDK=/útvonal/android-sdk \
RAYLIB_PATH=/útvonal/raylib \
./build_android.sh
```

Az elkészült APK: `SoloSystem.apk` a projekt gyökérkönyvtárában.

## Telepítés

```bash
adb install -r SoloSystem.apk
```

vagy másold fel a telefonra és engedélyezd az ismeretlen forrásból telepítést.

## Fontos tudnivalók

- A `main.cpp` Androidon kihagyja az exe-könyvtárba váltást; az adatfájlok és betűtípusok
  az APK `assets/` mappájából töltődnek be (raylib `__wrap_fopen` + `LoadFileText`).
- A `users.tsv` és `dungeons.tsv` mentése Androidon az alkalmazás belső tárhelyére történik.
- Az APK `arm64-v8a` ABI-ra készül (a legtöbb mai telefon). Más ABI-hoz állítsd az
  `ANDROID_ABI` változót (pl. `armeabi-v7a`, `x86_64`).
- A belépőpanelen az **ALAP FIÓK** gombbal érintőképernyőn is be lehet lépni
  (`sungjinwoo` / `shadow123`), mert Androidon a raylib NativeActivity nem nyit
  automatikusan virtuális billentyűzetet a szövegmezőkhöz.
