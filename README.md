# cforge-index

The library index for [cforge](https://github.com/ayush-kumar-21/cforge-cli).
`cforge add <name>` reads one file here, `<name>.toml`, to find the repository,
the versions and, for libraries without a `cforge.toml` of their own, how to
build them.

```sh
cforge search json
cforge add fmt            # newest version, recorded as fmt = { version = "^12.2.1" }
cforge add zlib@^1.3
```

## An entry

```toml
description = "Fast, safe formatting for C++"
git = "https://github.com/fmtlib/fmt"     # https://github.com/<owner>/<repo> only

[versions]                                 # version = git tag
"11.2.0" = "11.2.0"
"12.2.1" = "12.2.1"

[build]                                    # only if the library has no cforge.toml
sources = ["src/format.cc", "src/os.cc"]   # `*` inside a name, no `**`
include = ["include"]
defines = ["HAVE_UNISTD_H"]                # NAME or NAME=value
std = "c++17"                              # optional
public_defines = ["NAME"]                  # optional: -D for the library and for whoever uses it
requires = { fmt = ">=11, <13" }           # optional: other index libraries it is built against
```

Version keys are plain numbers (`1.2.3`); tags are exact git tags; no
pre-releases. A library that needs CMake, autotools or generated headers cannot
be listed yet.

## Adding a library

Open a pull request with one new `<name>.toml` and a small `smoke/<name>.cpp`
(a `main` that uses the library and returns 0 when it works). The `check`
workflow builds the oldest and newest version, then compiles and runs the smoke
test, on Linux, macOS and Windows.

Try it locally: `scripts/check-entries.sh <name>`. CI also builds `combo/main.cpp`
against the libraries in `combo/libs.txt` together (`scripts/check-combo.sh`), which
catches libraries that clash with each other; add yours there if it is widely used.

## Staying current

The `update` workflow runs weekly (`scripts/update-index.py`): it appends new
upstream tags (same prefix as the entry's own, plain numbers) and opens a pull
request. It never edits or removes an existing row. Merge when `check` is green;
if a new version needs another recipe, fix `[build]` on that pull request.
