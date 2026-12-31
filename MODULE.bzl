module(
    "libtiff",
    version = "4.7.2.1",
    deps = {
        "jpeg": "buckmod/libjpeg-turbo@3.2.2.1",
        "zlib": "buckmod/zlib@1.4.0.1",
        "zstd": "buckmod/zstd@1.6.0.1",
        "xz": "buckmod/xz@5.8.5.1",
    },
    dev_deps = {"cxx_rules": "buckmod/rules_cpp_toolchain@0.2.1"},
)
