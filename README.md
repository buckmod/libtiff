# buckmod/libtiff

Use `libtiff//:tiff` for C or `libtiff//:tiffxx` for C++ streams.
The stream target exports the C API and supports Boost.GIL's TIFF device.
Install CMake, Ninja and, on x86-64, NASM for libjpeg-turbo.
The Linux LP64 configuration enables JPEG (8 and 12 bits), Deflate, LZMA,
Zstandard and the built-in codecs. The headers in this port follow the
two configuration templates under upstream libtiff/.

The root can override the `jpeg`, `zlib`, `xz` and `zstd` bindings. For
example, set `buckmod.libtiff//:zlib = //system:zlib` under
`[label_bindings]`. A JPEG replacement needs libjpeg-turbo's dual-precision
API. The tests cover the upstream directory, tag and strip cases and a
Zstandard stream round trip.

## Use the port

Add the exact release to your project's `deps` and use the selected target
in a Buck2 dependency list.

```python
deps = {"libtiff": "buckmod/libtiff@4.7.2.1"}
```

Buck2 downloads the [upstream sources](https://download.osgeo.org/libtiff/tiff-4.7.2.tar.gz) and checks the
SHA-256 in `BUCK`. The consuming workspace provides the C/C++ and genrule
toolchains. Use a native little-endian Linux x86-64 or AArch64 host with
a recent Clang or GCC and GNU binutils.

## Verify

Install DotSlash. The standalone workspace uses the compiler under
`/usr/bin`. The consumer test checks public targets and the ELF dependencies
of static and shared links in a separate workspace.

```sh
./buck2 mod check
for compiler in clang gcc; do
    ./buck2 test //tests: -c cxx.compiler=$compiler
    tests/consumer.sh "$compiler"
done
```
