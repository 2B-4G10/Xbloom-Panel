#!/usr/bin/env python3
"""Writes the small files panels read to find their update.

  .github/update/stable.json  the newest stable release (every panel)
  .github/update/beta.json    the newest release of any kind (panels with Beta updates on)

Panels fetch them from raw.githubusercontent.com, which, unlike GitHub's API (60 requests an
hour per address), doesn't turn them away when many panels share one connection. Panels on
older firmware keep using the API and the /releases/latest redirect, so nothing changes for them.

  update_manifest.py beta   TAG DIR   a beta was published: point beta.json at it
  update_manifest.py stable TAG DIR   a stable release was published (or a beta promoted):
                                      point stable.json at it, and beta.json too unless a newer
                                      beta is already out

DIR holds the release's SHA256SUMS.txt and update file. A file is only ever moved forward to a
newer build, so running a command twice, or for an older release, changes nothing.
"""
import json, pathlib, re, sys

root = pathlib.Path(__file__).resolve().parent.parent
OUT = root / ".github/update"
UPDATE_FILE = "xbloom-panel-doubleshot-UPDATE-WiFi-or-USB.bin"


def entry(channel, tag, folder):
    m = re.fullmatch(r"v(.+)-ds\.(\d+)", tag)
    if not m:
        sys.exit(f"not a release tag: {tag}")
    sums = (folder / "SHA256SUMS.txt").read_text(encoding="utf-8")
    sha = next((l.split()[0] for l in sums.splitlines() if l.strip().endswith(UPDATE_FILE)), None)
    if not sha or not re.fullmatch(r"[0-9a-f]{64}", sha):
        sys.exit(f"no checksum for {UPDATE_FILE} in SHA256SUMS.txt")
    size = (folder / UPDATE_FILE).stat().st_size
    return {
        "tag": tag,
        "version": m.group(1),
        "build": int(m.group(2)),
        "channel": channel,
        "file": UPDATE_FILE,
        "url": f"https://github.com/2B-4G10/Xbloom-Panel/releases/download/{tag}/{UPDATE_FILE}",
        "size": size,
        "sha256": sha,
    }


def write(name, data):
    path = OUT / f"{name}.json"
    try:
        old = json.loads(path.read_text(encoding="utf-8")).get("build", 0)
    except (OSError, ValueError):
        old = 0
    if data["build"] < old:
        print(f"{name}.json already points at a newer build ({old}); left as it is")
        return
    OUT.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    print(f"{name}.json -> {data['tag']}")


if __name__ == "__main__":
    if len(sys.argv) != 4 or sys.argv[1] not in ("beta", "stable"):
        sys.exit(__doc__)
    cmd, tag, folder = sys.argv[1], sys.argv[2], pathlib.Path(sys.argv[3])
    data = entry(cmd, tag, folder)
    if cmd == "stable":
        write("stable", data)
    write("beta", data)  # beta panels follow the newest release of either kind
