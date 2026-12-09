#!/usr/bin/env python3
"""Keeps the two changelogs in step with the releases.

  CHANGELOG.md       every stable release (what every panel gets)
  BETA-CHANGELOG.md  every beta, with a line saying whether it has reached everyone yet

  changelog.py beta    TAG NOTES   a beta was published: add it to BETA-CHANGELOG.md
  changelog.py stable  TAG NOTES   a stable release was published (or a beta was promoted to
                                   stable): add it to CHANGELOG.md, mark the waiting betas as
                                   released, save its notes and empty .github/release-notes.md

TAG is the release tag (v4.20.003-ds.35). NOTES is the release page's text (the file table and
checksums are dropped). Running a command twice for the same tag changes nothing.
"""
import datetime, os, re, sys, pathlib

root = pathlib.Path(__file__).resolve().parent.parent
REPO = os.environ.get("GITHUB_REPOSITORY", "2B-4G10/Xbloom-Panel")
STABLE_FILE = root / "CHANGELOG.md"
BETA_FILE = root / "BETA-CHANGELOG.md"
PENDING = ("⏳ **Beta only, for now:** offered to panels with **Beta updates** on. · "
           "**تجريبي حاليًا:** يصل فقط إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.")


def url(tag):
    return f"https://github.com/{REPO}/releases/tag/{tag}"


def parse(tag):
    m = re.fullmatch(r"v(.+)-ds\.(\d+)", tag)
    if not m:
        sys.exit(f"not a release tag: {tag}")
    return m.group(1), m.group(2)


def body(notes, stable):
    """The release page's text, cut down to the notes themselves."""
    notes = notes.split("## 📦 Which file", 1)[0]
    out, skip = [], False
    for line in notes.splitlines():
        if line.startswith("> [!WARNING]"):
            skip = True  # the beta banner the release adds
            continue
        if skip and line.startswith(">"):
            continue
        skip = False
        if line.strip() == "---" or line.startswith("## ☕ What's new"):
            continue
        if stable:  # a promoted beta: drop the "this is a beta" remark from its notes
            line = re.sub(r"\s*This is a \*\*beta\*\*[^.]*\.", "", line)
            line = re.sub(r"\s*هذا إصدار \*\*تجريبي\*\*[^.]*\.", "", line)
        out.append(line)
    return "\n".join(out).strip() + "\n"


def insert(path, entry):
    """Adds an entry above the newest one (the first "## " heading)."""
    text = path.read_text(encoding="utf-8")
    m = re.search(r"^## ", text, flags=re.M)
    at = m.start() if m else len(text)
    path.write_text(text[:at] + entry + "\n\n" + text[at:], encoding="utf-8")


def save_notes(tag, notes):
    d = root / ".github/release-notes"
    d.mkdir(parents=True, exist_ok=True)
    keep = notes.split("## 📦 Which file", 1)[0]
    keep = "\n".join(l for l in keep.splitlines() if l.strip() != "---").strip() + "\n"
    (d / f"{tag}.md").write_text(keep, encoding="utf-8")


def beta(tag, notes):
    ver, build = parse(tag)
    if f"]({url(tag)})" in BETA_FILE.read_text(encoding="utf-8"):
        print(f"{tag} is already in BETA-CHANGELOG.md"); return
    head = f"## 🧪 [{ver} beta · build {build}]({url(tag)}) · {today()}"
    insert(BETA_FILE, f"{head}\n\n<!-- status:{tag} -->\n> {PENDING}\n\n{body(notes, False).rstrip()}")
    save_notes(tag, notes)
    print(f"added {tag} to BETA-CHANGELOG.md")


def stable(tag, notes):
    ver, build = parse(tag)
    text = STABLE_FILE.read_text(encoding="utf-8")
    if f"]({url(tag)})" not in text:
        insert(STABLE_FILE, f"## ☕ [{ver} · build {build}]({url(tag)}) · {today()}\n\n{body(notes, True).rstrip()}")
        print(f"added {tag} to CHANGELOG.md")
    # Every beta up to this build that was still waiting is now in everyone's hands; a newer
    # beta keeps waiting.
    beta_text = BETA_FILE.read_text(encoding="utf-8")
    newer = False
    def mark(m):
        nonlocal newer
        t = m.group(1)
        if int(parse(t)[1]) > int(build):
            newer = True
            return m.group(0)
        if t == tag:
            done = (f"✅ **Now stable:** promoted on {today()}, so every panel gets it. Its notes are in the [changelog](CHANGELOG.md). · "
                    f"**صار مستقرًا:** في {today()}، فيصل إلى كل الشاشات. ملاحظاته في [سجل التغييرات](CHANGELOG.md).")
        else:
            done = (f"✅ **Released to everyone** in [{ver} · build {build}]({url(tag)}) on {today()}. See the [changelog](CHANGELOG.md). · "
                    f"**وصل إلى الجميع** في [{ver} · build {build}]({url(tag)}) في {today()}. راجع [سجل التغييرات](CHANGELOG.md).")
        return f"<!-- status:{t} -->\n> {done}"
    BETA_FILE.write_text(re.sub(r"<!-- status:(\S+) -->\n> " + re.escape(PENDING), mark, beta_text), encoding="utf-8")
    save_notes(tag, notes)
    if newer:  # the pending notes also cover a newer beta: keep them for its release
        return
    # The notes are out: start the next ones empty (keeping the guide comment).
    pending = root / ".github/release-notes.md"
    m = re.search(r"<!--.*?-->", pending.read_text(encoding="utf-8"), flags=re.S)
    pending.write_text((m.group(0) + "\n") if m else "", encoding="utf-8")


def today():
    if os.environ.get("RELEASE_DATE"):  # the release's own date, when filling in an older one
        return os.environ["RELEASE_DATE"]
    return datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d")


if __name__ == "__main__":
    if len(sys.argv) != 4 or sys.argv[1] not in ("beta", "stable"):
        sys.exit(__doc__)
    cmd, tag, notes = sys.argv[1], sys.argv[2], pathlib.Path(sys.argv[3]).read_text(encoding="utf-8")
    (beta if cmd == "beta" else stable)(tag, notes)
