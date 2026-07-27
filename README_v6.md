# FFmpegKit 6.1.6

基于 [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) 修改，专门用于编译 **FFmpeg 6.1.6** 版本的 Android AAR。

此仓库与 [ffmpeg-kit-8.1.2](https://github.com/xialiag/ffmpeg-kit-8.1.2) 共享同一套源码，通过构建脚本自动检测 FFmpeg 版本，条件选择正确的源文件和编译参数。

## 适用场景

为 [BBDownAndroid](https://github.com/xialiag/BBDownAndroid) 提供 FFmpeg 6.x 的 AAR 依赖。FFmpeg 6.x 版本库体积更小、内存占用更低，适合对资源敏感的设备。

## 构建

```bash
export ANDROID_SDK_ROOT=/path/to/android-sdk
export ANDROID_NDK_ROOT=/path/to/android-ndk

# 将 FFmpeg 6.1.6 源码放入 src/ffmpeg
./android.sh \
  --disable-arm-v7a --disable-arm-v7a-neon \
  --disable-x86 --disable-x86-64 \
  --enable-android-media-codec --enable-android-zlib \
  --full
```

产物：`prebuilt/bundle-android-aar/ffmpeg-kit/ffmpeg-kit.aar`

将 AAR 命名为 `ffmpeg-kit-full-v6.aar` 放入 BBDownAndroid 的 `app/libs/` 目录。

## 与 FFmpeg 8.x 的差异

| 差异点 | 6.1.6 | 8.1.2 |
|--------|-------|-------|
| 源文件结构 | 扁平命名 `fftools_ffmpeg.c` | 目录结构 `fftools/ffmpeg.c` |
| Lavf 版本 | Lavf60.16.101 | Lavf62.x |
| configure | 支持 `--disable-postproc` | 已移除 |
| 库体积 | 较小 | 较大 |
| 内存占用 | 较低 | 较高 |

## 致谢

- [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) — 原版 FFmpegKit
- [FFmpeg](https://ffmpeg.org/) — 多媒体处理库
