# FFmpegKit for ARM Android

提供已编译的 FFmpegKit AAR，适用于 ARM64 (arm64-v8a) Android 设备。

## 下载

在 [Releases](../../releases) 页面下载：

| 文件 | FFmpeg 版本 | 说明 |
|------|------------|------|
| `ffmpeg-kit-full-v6.aar` | 6.1.6 | 库体积小，内存占用低 |
| `ffmpeg-kit-full-v9.aar` | 9.0 | 编码器版本最新 |

## 使用

将 AAR 放入项目的 `app/libs/` 目录，`build.gradle` 中引用：

```groovy
dependencies {
    implementation files('libs/ffmpeg-kit-full-v6.aar')
    // 或
    implementation files('libs/ffmpeg-kit-full-v9.aar')
}
```

## 源码编译

本仓库基于 [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) 修改，一套源码支持编译 FFmpeg 6.x 和 8.x/9.x。构建脚本自动检测 `src/ffmpeg` 目录下的 FFmpeg 版本，无需手动指定。

```bash
export ANDROID_SDK_ROOT=/path/to/android-sdk
export ANDROID_NDK_ROOT=/path/to/android-ndk

./android.sh \
  --disable-arm-v7a --disable-arm-v7a-neon \
  --disable-x86 --disable-x86-64 \
  --enable-android-media-codec --enable-android-zlib \
  --full
```
