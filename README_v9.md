# FFmpegKit 9.0

基于 [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) 修改，专门用于编译 **FFmpeg 9.0** 版本的 Android AAR。

此仓库与 [ffmpeg-kit-6.1.6](https://github.com/xialiag/ffmpeg-kit-6.1.6) 共享同一套源码，通过构建脚本自动检测 FFmpeg 版本，条件选择正确的源文件和编译参数。

## 适用场景

为 [BBDownAndroid](https://github.com/xialiag/BBDownAndroid) 提供 FFmpeg 9.x 的 AAR 依赖。FFmpeg 9.0 是最新稳定版（2026-08-04 发布），编码器版本更新，支持更多特性。

## 构建

```bash
export ANDROID_SDK_ROOT=/path/to/android-sdk
export ANDROID_NDK_ROOT=/path/to/android-ndk

# 将 FFmpeg 9.0 源码放入 src/ffmpeg
./android.sh \
  --disable-arm-v7a --disable-arm-v7a-neon \
  --disable-x86 --disable-x86-64 \
  --enable-android-media-codec --enable-android-zlib \
  --full
```

产物：`prebuilt/bundle-android-aar/ffmpeg-kit/ffmpeg-kit.aar`

将 AAR 命名为 `ffmpeg-kit-full-v9.aar` 放入 BBDownAndroid 的 `app/libs/` 目录。

## FFmpeg 9.x 特有的适配

与 8.x 相同的适配（9.0 的 fftools 目录结构、源文件列表与 8.x 完全一致）：

| 适配项 | 说明 |
|--------|------|
| `fftools/` 目录结构 | fftools 源码位于子目录 |
| 新增源文件 | `ffmpeg_dec.c`, `ffmpeg_enc.c`, `ffmpeg_sched.c`, `graph/`, `resources/`, `textformat/` |
| `stdbit.h` 兼容 | NDK 不支持 C23，提供兼容头文件 |
| `AV_LOG_STDERR` 移除 | 在 `ffmpegkit.h` 中定义兼容常量 |
| 弱符号修复 | `ffprobe.c` 的 `show_help_default` 等符号用 `__attribute__((weak))` 避免冲突 |
| 警告抑制 | 额外 4 种新编译警告 |
| 线程安全 | fftools 全局状态用 `__thread` + `ffmpeg_var_cleanup()`，支持同进程多次执行 |

## 与 FFmpeg 6.x 的差异

| 差异点 | 6.1.6 | 9.0 |
|--------|-------|-----|
| 源文件结构 | 扁平命名 `fftools_ffmpeg.c` | 目录结构 `fftools/ffmpeg.c` |
| Lavf 版本 | Lavf60.16.101 | Lavf63.x |
| configure | 支持 `--disable-postproc` | 已移除 |
| 库体积 | 较小 | 较大 |
| 内存占用 | 较低 | 较高 |

## 致谢

- [arthenica/ffmpeg-kit](https://github.com/arthenica/ffmpeg-kit) — 原版 FFmpegKit
- [FFmpeg](https://ffmpeg.org/) — 多媒体处理库
