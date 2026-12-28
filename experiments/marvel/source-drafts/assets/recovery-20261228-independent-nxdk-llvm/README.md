# Independent gameplay verification toolchain restoration — December 28, 2026

This is a source-only reproducibility record of the official toolchain restored into a distinct cloud workspace directory for independent later gameplay-source translation-unit checks. It is **not an SDK library build, a native compile/link, a guest test, or any change to main startup verification**. No original/converted game assets, proprietary binaries, SDK package payloads, secrets or private logs are attached or committed.

## Official SDK source

Source: [XboxDev/nxdk pinned README](https://github.com/XboxDev/nxdk/blob/848bc0e9b4cfbc07905b95acd63d7a08f82f89dc/README.md). Normal official public Git access restored the exact root `848bc0e9b4cfbc07905b95acd63d7a08f82f89dc`, checked out detached. The root and all eleven recursive Gitlinks match `NXDK-PINS.txt` (first row root SHA; subsequent rows exact commit and relative path); clean root and submodule working trees. Pin manifest SHA256 `ecdad3c4d27129c849a8d68cfe6b86d73ba58598075812d3f2f785d2df8dc2a2`. Original Xbox pdclib, platform, winapi, xboxkrnl and SDL source headers are present, but no SDK archives/objects were compiled.

For a fresh empty writable local directory, use ordinary official retrieval:

```sh
git init nxdk
cd nxdk
git remote add origin https://github.com/XboxDev/nxdk.git
git fetch --depth=1 origin 848bc0e9b4cfbc07905b95acd63d7a08f82f89dc
git checkout --detach FETCH_HEAD
git submodule update --init --recursive --depth 1
{ git rev-parse HEAD; git submodule status --recursive | awk '{print $1"  "$2}'; } > ../actual-pins.txt
# Compare actual-pins.txt byte-for-byte with NXDK-PINS.txt; reject any +, -, U status or dirty tree.
```

## Official compiler packages

Rather than download the full upstream LLVM 19.1.7 Linux X64 distribution (1,653,440,720 B), use the compatible official Debian trixie amd64 subset, exact Debian package version `1:19.1.7-3+b1` (nine packages, 67,224,272 B combined). [Upstream release](https://github.com/llvm/llvm-project/releases/tag/llvmorg-19.1.7), [Debian clang-19 package](https://packages.debian.org/trixie/amd64/clang-19). The official `https://deb.debian.org/debian/dists/trixie/InRelease` was fetched and verified via the installed Debian archive trusted keyring and `sqv --cleartext --output=Release`. Three valid signer fingerprints: `04B54C3CDCA79751B16BC6B5225629DF75B188BD`, `41587F7DB8C774BCCF131416762F67A0B2C39DE4`, `B8B80B5B623EAB6AD8775C45B7C5D7D6350947F8`. Authenticated Release is Debian 13.8, dated November 21, 2026, 09:15:44 UTC. InRelease SHA256 `bfacad4ca61899ce20d4a0d439f29339f66541561b67506364efb88e27dee870`, extracted Release `85db0e6a65df5e63f8fc362ea469eac0f123df5b639a7eefdd08435cac082e83`, authenticated `main/binary-amd64/Packages.xz` 9,679,304 B SHA256 `be3d7d96a040eda0505c1808cccc67f183bbc05dff0842c50f88e6c396557412`.

`DEBIAN-PACKAGES.tsv` enumerates the signed package names, versions, architectures, sizes, SHA256 and exact Debian archive relative paths. For recovery use the official archive, authenticate index with Debian keyring before reading metadata, then compare all listed metadata exactly and verify each complete package size and SHA256; stop on missing/mismatched/denied inputs. Download to distinct writable directory and use `dpkg-deb -x` into a private local `root/` (no maintainer scripts or system installation). Actual nine packages were downloaded individually, checksums and byte counts matched before extracting. A future mutable Debian index may change: do not silently substitute versions or bytes, and no unofficial downloads.

## Local environment and verified scope

Place `nxdk/` and `debian-trixie/root/` under the distinct toolchain directory. Set only local process environment:

```sh
T=/absolute/independent-toolchain/debian-trixie/root
export NXDK_DIR=/absolute/independent-toolchain/nxdk
export PATH="$T/usr/lib/llvm-19/bin:$PATH"
export LD_LIBRARY_PATH="$T/usr/lib/x86_64-linux-gnu:$T/usr/lib/llvm-19/lib"
```

Observed actual `clang` and `clang++`: Debian clang version 19.1.7 (3+b1), x86_64-pc-linux-gnu host; `lld-link`: Debian LLD 19.1.7; `llvm-ar` and `llvm-readobj`: Debian LLVM version 19.1.7, optimized build. `lld` generic driver reported expected platform-specific invocation. `ldd` of compiler, linker and readobj showed no unresolved host dynamic dependencies; genuine local signed libLLVM/libclang were selected. Compiler resource directory resolves under this extracted root (`usr/lib/llvm-19/lib/clang/19`), with `include/stdint.h` present. Tool binaries/libraries/header hashes appear in `TOOLCHAIN-BINARIES-SHA256SUMS` relative to the extracted `root/`, including symlink alias target bytes. No compilation was undertaken; version commands and dependency inspection only. The unmodified NXDK wrapper uses i386-pc-win32, pentium3, freestanding, nostdlib and actual source SDK include roots. Full SDK prerequisites bison, flex and cmake were absent; no SDK build promised. Exact broader product C/H and compile settings are separate prerequisites; no synthetic stubs or inferred ABI. Do not treat restored tools as actual native gameplay or evidence of any held verification.
