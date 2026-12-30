http_archive(
    name = "source",
    urls = ["https://codeload.github.com/lz4/lz4/tar.gz/refs/tags/v1.12.0"],
    sha256 = "90da509d3f0e5d4c6457ab1046a32c986a8e0785ab899086df1cffbcc2220954",
    strip_prefix = "lz4-1.12.0",
    type = "tar.gz",
    sub_targets = {
        "lib": [
            "lib/lz4.c",
            "lib/lz4hc.c",
            "lib/lz4frame.c",
            "lib/lz4file.c",
            "lib/xxhash.c",
        ],
        "lib/lz4.h": ["lib/lz4.h"],
        "lib/lz4hc.h": ["lib/lz4hc.h"],
        "lib/lz4frame.h": ["lib/lz4frame.h"],
        "lib/lz4frame_static.h": ["lib/lz4frame_static.h"],
        "lib/lz4file.h": ["lib/lz4file.h"],
        "private": ["lib"],
        "tools": ["tests/tools"],
        "programs": ["programs"],
        "unit": [
            "tests/unit/lz4frame_helpers.c",
            "tests/unit/unittest.c",
            "tests/unit/unittest_lz4.c",
            "tests/unit/unittest_lz4frame.c",
            "tests/unit/unittest_lz4frameMT.c",
            "tests/unit/unittest_lz4hc.c",
            "tests/tools/datagen.c",
            "programs/timefn.c",
        ],
        "fuzzer": ["tests/fuzz/fuzzer.c"],
        "frametest": ["tests/fuzz/frametest.c"],
    },
    visibility = ["//tests:"],
)

prebuilt_cxx_library(
    name = "internal",
    header_only = True,
    header_dirs = [":source[private]"],
    visibility = ["//tests:"],
)

cxx_library(
    name = "lz4",
    srcs = [":source[lib]"],
    deps = [":internal"],
    header_namespace = "",
    exported_headers = {
        "lz4.h": ":source[lib/lz4.h]",
        "lz4hc.h": ":source[lib/lz4hc.h]",
        "lz4frame.h": ":source[lib/lz4frame.h]",
        "lz4frame_static.h": ":source[lib/lz4frame_static.h]",
        "lz4file.h": ":source[lib/lz4file.h]",
    },
    preprocessor_flags = ["-DXXH_NAMESPACE=LZ4_", "-DLZ4F_MULTITHREAD=1"],
    compiler_flags = ["-pthread"],
    exported_linker_flags = ["-pthread"],
    soname = "liblz4.so.1",
    visibility = ["PUBLIC"],
)
