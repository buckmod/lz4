# lz4

This Buckmod port fetches [the upstream archive](https://codeload.github.com/lz4/lz4/tar.gz/refs/tags/v1.12.0) by SHA-256 and
uses the consuming project's C/C++ toolchain. Add `lz4//:lz4`
to the target's `deps`.

For a local checkout under `vendor/lz4`, add this entry to `deps` in
the root `MODULE.bzl` and run `./buck2 mod resolve`.

```python
"lz4": local("vendor/lz4", package = "buckmod/lz4"),
```

Once the package is published, use the Registry directly.

```sh
./buckmod add buckmod/lz4@1.12.0.1 --yes
```

## LZ4 1.12.0

The library exports the block, high-compression, frame and file APIs.
Both link styles enable multithreaded frame compression and link pthreads.
The private `LZ4_` prefix avoids collisions with other bundled copies of
xxHash. The shared library uses `liblz4.so.1`.

The upstream unit runner covers block, HC, frame, file and multithreaded
frame operations. The block and frame fuzz drivers use seed 1 and 128
iterations each. Increase the iteration count in `tests/BUCK` for longer
stress runs.

## Development

On Linux install DotSlash, Clang or GCC with its C++ driver, binutils,
tar and gzip. Run the tests from the repository root. Replace `clang` with
`gcc` to use GCC.

```sh
./buck2 mod check
./buck2 test //tests: -c cxx.compiler=clang
tests/consumer.sh clang
```

The consumer test imports this checkout in a separate workspace under
the alias `dep` and builds the C++ probe with static and shared linkage.
