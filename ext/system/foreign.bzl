"""Macros for foreign (CMake) builds that cooperate with Bazel's scheduler."""

load("@rules_foreign_cc//foreign_cc:defs.bzl", _cmake = "cmake")
load("@system_libs//:defs.bzl", "HOST_CPUS")

# Cores reserved per foreign build: 3/4 of the host (at least 1).
# Used both as the Bazel resource reservation and as the inner build parallelism,
# so Bazel schedules around what the build really consumes.
FOREIGN_CPUS = max(1, HOST_CPUS * 3 // 4)

def cmake(name, env = {}, tags = [], **kwargs):
    _cmake(
        name = name,
        env = dict(env, CMAKE_BUILD_PARALLEL_LEVEL = str(FOREIGN_CPUS)),
        tags = tags + ["cpu:%d" % FOREIGN_CPUS],
        **kwargs
    )
