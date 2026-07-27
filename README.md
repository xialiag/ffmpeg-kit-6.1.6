# FFmpegKit (Dual Version)

基于 [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) 的修改版，**一套源码支持编译 FFmpeg 6.x 和 8.x 两个版本**，通过编译时自动检测 FFmpeg 版本，条件选择正确的源文件和编译参数。

## 与原版的区别

原版 ffmpeg-kit 仅支持特定版本的 FFmpeg。本修改版通过以下机制实现双版本支持：

1. **构建脚本版本检测**（`scripts/android/ffmpeg.sh`）：从 FFmpeg 源码的 `RELEASE` 或 `VERSION` 文件读取版本号，自动应用对应的 configure 选项和源码补丁。

2. **ndk-build 版本检测**（`android/jni/Android.mk`）：从预编译头文件读取 `LIBAVFORMAT_VERSION_MAJOR`，自动选择正确的源文件列表和编译标志。

3. **头文件兼容**：FFmpeg 8.x 新增的 `fftools/` 目录结构、`stdbit.h`、`AV_LOG_STDERR` 等变更通过条件编译和兼容头文件处理。

### FFmpeg 6.x 与 8.x 差异

| 差异点 | FFmpeg 6.x | FFmpeg 8.x |
|--------|-----------|-----------|
| 源文件结构 | 扁平命名 `fftools_ffmpeg.c` | 目录结构 `fftools/ffmpeg.c` |
| 新增源文件 | — | `ffmpeg_dec.c`, `ffmpeg_enc.c`, `ffmpeg_sched.c`, `graph/`, `resources/`, `textformat/` |
| configure 选项 | 支持 `--disable-postproc` | 已移除该选项 |
| 头文件路径 | `fftools_ffmpeg.h` | `fftools/ffmpeg.h` |
| 编译警告 | 标准抑制 | 额外抑制 4 种新警告 |

## 构建

### 前置环境

- Android SDK (API 33+)
- Android NDK (r22b - r25b)
- JDK 17+
- pkg-config, autoconf, automake, libtool

### 编译 FFmpeg 6.x

```bash
export ANDROID_SDK_ROOT=/path/to/android-sdk
export ANDROID_NDK_ROOT=/path/to/android-ndk

# 下载 FFmpeg 6.x 源码到 src/ffmpeg
# 确保 src/ffmpeg/RELEASE 包含版本号如 "6.1.6"

./android.sh \
  --disable-arm-v7a --disable-arm-v7a-neon \
  --disable-x86 --disable-x86-64 \
  --enable-android-media-codec --enable-android-zlib \
  --full
```

### 编译 FFmpeg 8.x

```bash
export ANDROID_SDK_ROOT=/path/to/android-sdk
export ANDROID_NDK_ROOT=/path/to/android-ndk

# 下载 FFmpeg 8.x 源码到 src/ffmpeg
# 确保 src/ffmpeg/RELEASE 包含版本号如 "8.1.2"

./android.sh \
  --disable-arm-v7a --disable-arm-v7a-neon \
  --disable-x86 --disable-x86-64 \
  --enable-android-media-codec --enable-android-zlib \
  --full
```

构建脚本会自动检测 `src/ffmpeg` 目录下的 FFmpeg 版本，无需手动指定。

### 产物位置

```
prebuilt/bundle-android-aar/ffmpeg-kit/ffmpeg-kit.aar
```

## Releases

编译好的 AAR 发布在 [Releases](../../releases) 页面：

- **ffmpeg-kit-full-v6.aar** — 基于 FFmpeg 6.1.6 编译，库体积小、内存占用低
- **ffmpeg-kit-full-v8.aar** — 基于 FFmpeg 8.1.2 编译，编码器版本最新

将 AAR 放入 [BBDownAndroid](https://github.com/xialiag/BBDownAndroid) 项目的 `app/libs/` 目录即可使用。

## 修改的文件清单

| 文件 | 修改内容 |
|------|---------|
| `scripts/android/ffmpeg.sh` | 添加版本检测、条件 configure 选项、头文件路径修复 |
| `scripts/source.sh` | FFmpeg 源码下载版本适配 |
| `android/jni/Android.mk` | 版本检测、条件源文件列表、条件编译标志 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/ffmpegkit.c` | 头文件包含路径适配 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/ffmpegkit.h` | AV_LOG_STDERR 兼容定义 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/ffmpegkit_abidetect.c` | 头文件包含路径适配 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/ffprobekit.c` | 弱符号修复、头文件适配 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/stdbit.h` | C23 stdbit.h 兼容头文件（NDK 不支持） |
| `android/ffmpeg-kit-android-lib/src/main/cpp/compat/` | 兼容性源文件 |
| `android/ffmpeg-kit-android-lib/src/main/cpp/fftools/` | FFmpeg 8.x fftools 头文件 |

## 致谢

- [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) — 原版 FFmpegKit
- [FFmpeg](https://ffmpeg.org/) — 多媒体处理库
