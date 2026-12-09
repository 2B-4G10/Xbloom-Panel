# PlatformIO pre-script: leave LVGL's ARM assembly (Helium and NEON blenders) out of the build.
# Those files only apply to ARM chips; on the ESP32-S3 they assemble to nothing. With ESP-IDF 6
# (platform 61.x) they no longer even assemble: LVGL 9.1 includes esp_attr.h from them, which now
# pulls in C headers the assembler can't read.
Import("env")


def skip(node):
    return None


env.AddBuildMiddleware(skip, "*lvgl*/blend/helium/*.S")
env.AddBuildMiddleware(skip, "*lvgl*/blend/neon/*.S")
