load(":cases.bzl", "CASES")

http_archive(
    name = "source",
    urls = ["https://download.osgeo.org/libtiff/tiff-4.7.2.tar.gz"],
    sha256 = "672bd7d10aee4606171afb864f3570b83340f6a33e2c186dc0512f7145ffdf6a",
    strip_prefix = "tiff-4.7.2",
    type = "tar.gz",
    sub_targets = {
        "lib": ["libtiff/tif_" + f + ".c" for f in """
            aux close codec color compress dir dirinfo
            dirread dirwrite dumpmode error extension fax3 fax3sm
            flush getimage hash_set jpeg jpeg_12 luv lzma
            lzw next ojpeg open packbits pixarlog predict
            print read strip swab thunder tile unix
            version warning write zip zstd
        """.split()],
        "stream": ["libtiff/tif_stream.cxx"],
        "libtiff": ["libtiff"],
        "test": ["test"],
        "check": ["test/check_tag.c"],
        "strip": ["test/strip.c", "test/test_arrays.c"],
    } | {
        f: ["libtiff/" + f] for f in ["tiff.h", "tiffio.h", "tiffio.hxx", "tiffvers.h"]
    } | {
        case: ["test/" + case + ".c"] for case in CASES
    },
    visibility = ["//tests:"],
)

prebuilt_cxx_library(
    name = "internal",
    header_only = True,
    header_dirs = [":source[libtiff]"],
    visibility = ["//tests:"],
)

cxx_library(
    name = "config",
    header_namespace = "",
    exported_headers = ["tif_config.h"],
    visibility = ["//tests:"],
)

[
    bindable_alias(name = name, actual = label)
    for name, label in {
        "jpeg": "jpeg//:jpeg",
        "xz": "xz//:lzma",
        "zlib": "zlib//:zlib",
        "zstd": "zstd//:zstd",
    }.items()
]

cxx_library(
    name = "tiff",
    srcs = [":source[lib]"],
    header_namespace = "",
    exported_headers = {
        "tiff.h": ":source[tiff.h]",
        "tiffconf.h": "tiffconf.h",
        "tiffio.h": ":source[tiffio.h]",
        "tiffvers.h": ":source[tiffvers.h]",
    },
    deps = [":config", ":internal"],
    # GNU ld needs the codec DSOs on the final link line. At runtime the
    # executable's DT_RUNPATH only resolves its own direct dependencies.
    exported_deps = [":jpeg", ":xz", ":zlib", ":zstd"],
    linker_flags = ["-Wl,-rpath,$ORIGIN"],
    exported_linker_flags = ["-lm"],
    soname = "libtiff.so.6",
    visibility = ["PUBLIC"],
)

cxx_library(
    name = "tiffxx",
    srcs = [":source[stream]"],
    header_namespace = "",
    exported_headers = {"tiffio.hxx": ":source[tiffio.hxx]"},
    deps = [":config", ":internal"],
    exported_deps = [":tiff"],
    linker_flags = ["-Wl,-rpath,$ORIGIN"],
    soname = "libtiffxx.so.6",
    visibility = ["PUBLIC"],
)
