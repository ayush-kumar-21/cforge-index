#!/usr/bin/env python3
"""Add new upstream releases to the library index.

    python3 scripts/update-index.py [index-dir]     (default: .)

For every index/<name>.toml it lists the tags of the entry's git repository and
appends the ones that are newer than the entry's newest version and look like
the entry's own tags (same prefix, plain numbers: no rc, beta, ...). Existing
rows are never changed or removed, so a release already listed stays as it was.
A recipe ([build]) is not touched: if a new version needs another one, the
index CI fails on the pull request and a person fixes it.
"""
import os, re, subprocess, sys, tomllib

MAX_NEW = 10  # per library per run; a long-dormant entry catches up over a few runs
NUM = r"(?:0|[1-9]\d*)(?:\.(?:0|[1-9]\d*))*"

def key(v):
    return tuple(int(x) for x in v.split("."))

def tags(url):
    out = subprocess.run(["git", "ls-remote", "--tags", "--refs", "--", url], check=True, capture_output=True, text=True, timeout=60,
                         env={**os.environ, "GIT_TERMINAL_PROMPT": "0", "GIT_ALLOW_PROTOCOL": "https"}).stdout
    return [l.split("\t")[1].removeprefix("refs/tags/") for l in out.splitlines() if "\t" in l]

def update(path):
    text = open(path).read()
    entry = tomllib.loads(text)
    versions = entry["versions"]
    newest = max(versions, key=key)
    prefix = versions[newest].removesuffix(newest)
    if prefix + newest != versions[newest]:
        print(f"{path}: skipped (tag {versions[newest]!r} is not a prefix plus {newest!r})")
        return 0
    remote = tags(entry["git"])
    for v, t in versions.items():
        if t not in remote:
            print(f"{path}: warning: tag {t!r} of {v} is no longer in the repository")
    new = {}
    for t in remote:
        m = re.fullmatch(re.escape(prefix) + f"({NUM})", t)
        if m and key(m[1]) > key(newest) and m[1] not in versions:
            new[m[1]] = t
    new = dict(sorted(new.items(), key=lambda kv: key(kv[0]))[-MAX_NEW:])
    if not new:
        return 0
    lines = text.splitlines(keepends=True)
    start = next(i for i, l in enumerate(lines) if l.strip() == "[versions]")
    end = start + 1
    while end < len(lines) and not lines[end].lstrip().startswith("["):
        end += 1
    while lines[end - 1].strip() == "":  # insert after the last row, before any blank gap
        end -= 1
    lines[end:end] = [f'"{v}" = "{t}"\n' for v, t in new.items()]
    open(path, "w").write("".join(lines))
    print(f"{path}: added {', '.join(new)}")
    return len(new)

def main():
    d = sys.argv[1] if len(sys.argv) > 1 else "."
    added = failed = 0
    for f in sorted(os.listdir(d)):
        if f.endswith(".toml"):
            try:
                added += update(os.path.join(d, f))
            except Exception as e:  # one unreachable repository must not stop the others
                failed += 1
                print(f"{f}: could not check: {e}", file=sys.stderr)
    print(f"{added} new version(s)")
    if failed and not added:
        sys.exit(1)

main()
