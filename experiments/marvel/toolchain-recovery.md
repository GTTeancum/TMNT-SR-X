# Private native verification toolkit

The native build uses public NXDK pin `848bc0e9b4cfbc07905b95acd63d7a08f82f89dc` and exactly its recursive gitlinks; official git clone and `git submodule update --init --recursive`. No private repository CLI credentials are required for this public toolchain. Build via `make -C xbox sdk-libs -j8` with environment below from a connector-materialized, independently Git-blob-verified checkout.

Debian trixie signed packages clang-19/lld-19/llvm-19 `1:19.1.7-3+b1`, user-local (no root package changes); SDK sample SDL compile/link/XBE/XISO succeeded. Use a private apt list/cache/source and `apt-get download` verified packages, `dpkg-deb -x` into `debian-local`. Also cmake 3.31.6, flex 2.6.4, bison 3.8.2.

```
export NXDK_DIR="$TOOLCHAIN/nxdk"
export PATH="$NXDK_DIR/bin:$TOOLCHAIN/debian-local/usr/lib/llvm-19/bin:$TOOLCHAIN/debian-local/usr/bin:$PATH"
export LD_LIBRARY_PATH="$TOOLCHAIN/debian-local/usr/lib/x86_64-linux-gnu:$TOOLCHAIN/debian-local/usr/lib/llvm-19/lib"
```

Public tex3ds v2.1.2 `f411651ce8d3207cb10a54331d7b72e8afcd6c3c`, built original source with g++ C++11, ImageMagick7 Q16 development headers/shared libs from official Debian packages, native executable with local library rpath. Synthetic 8x8 converter sanity passed; separate actual source-to-native artifact proof required.

Official public xemu release v0.8.141 x86_64 AppImage SHA256 `0e274471558e4a894e7d95e212a92fe33b22ae4bb283798a78b12139b10ba6e3`; extract AppImage. Headless version initialization verified with `SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 SDL_AUDIODRIVER=dummy` and private XDG_CONFIG_HOME/XDG_DATA_HOME/XDG_CACHE_HOME. Actual guest boot is separate. Use only user-provided authorized BIOS/MCPX/EEPROM; never download firmware. Use actual private working copies of mutable disk/EEPROM. Public official release xemu-hdd-image 1.0 ZIP integrity CRC verified, freshly downloaded blank disk, not claimed identical to prior diagnostic disk. No native binaries, firmware, original/converted assets, or emulator state in Git.
