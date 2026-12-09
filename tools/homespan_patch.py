# PlatformIO pre-build script: keeps Apple Home (the HomeSpan library) asleep until it is
# turned on.
#
# HomeSpan sets itself up from Arduino's init() hook, before setup(): it switches the
# Wi-Fi radio on and changes its settings on every start, even on panels that never
# use Apple Home. That would take internal RAM before the display and Bluetooth get
# theirs. This renames the hook to homespan_late_init(), which src/homekit.cpp calls
# only when Apple Home is on. Runs after the libraries are downloaded and before
# anything is compiled; a library that is already patched is left alone.
from pathlib import Path

Import("env")  # noqa: F821 (provided by PlatformIO)

src = Path(env.subst("$PROJECT_LIBDEPS_DIR"), env.subst("$PIOENV"), "HomeSpan", "src")  # noqa: F821
PATCHES = {
    "HomeSpan.cpp": ('extern "C" void init(){', "void homespan_late_init(){"),
    "HomeSpan.h": ("friend void init();", "friend void homespan_late_init();"),
}

for name, (old, new) in PATCHES.items():
    path = src / name
    if not path.exists():
        raise SystemExit(f"homespan_patch: {path} not found (is HomeSpan in lib_deps?)")
    text = path.read_text(encoding="utf-8")
    if new in text:
        continue
    if text.count(old) != 1:
        raise SystemExit(f"homespan_patch: '{old}' not found once in {name}; check the HomeSpan version")
    path.write_text(text.replace(old, new), encoding="utf-8")
    print(f"homespan_patch: {name} patched")
