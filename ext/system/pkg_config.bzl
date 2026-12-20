"""Repository rule that checks system packages via pkg-config and exposes them as cc_library targets."""

def _impl(rctx):
    pkgconf = rctx.which("pkg-config")
    if not pkgconf:
        fail("pkg-config not found. Install it (e.g. 'sudo apt install pkg-config').")

    # Default search path of the host pkg-config, forwarded to sandboxed CMake builds.
    pc_path = rctx.execute([pkgconf, "--variable=pc_path", "pkg-config"]).stdout.strip()
    nproc = rctx.execute(["nproc"]).stdout.strip()
    cpus = int(nproc) if nproc.isdigit() else 1
    rctx.file("defs.bzl", "PKG_CONFIG_PATH = %s\nHOST_CPUS = %d\n" % (repr(pc_path), cpus))

    build = ['load("@rules_cc//cc:defs.bzl", "cc_library")', ""]
    for target, modules in rctx.attr.targets.items():
        mods = modules.split(" ")
        missing = [m for m in mods if rctx.execute([pkgconf, "--exists", m]).return_code != 0]
        if missing:
            fail("Missing system pkg-config package(s) %s for target '%s'.\nHint: %s" % (
                missing,
                target,
                rctx.attr.hints.get(target, "install the matching -dev package"),
            ))
        res = rctx.execute([pkgconf, "--libs"] + mods)
        if res.return_code != 0:
            fail("pkg-config --libs failed for %s: %s" % (mods, res.stderr))
        build.append("""cc_library(
    name = "%s",
    linkopts = %s,
    visibility = ["//visibility:public"],
)
""" % (target, repr(res.stdout.strip().split(" "))))
    rctx.file("BUILD.bazel", "\n".join(build))

pkg_config_repository = repository_rule(
    implementation = _impl,
    attrs = {
        "targets": attr.string_dict(doc = "target name -> space separated pkg-config modules"),
        "hints": attr.string_dict(doc = "target name -> install hint"),
    },
    local = True,
    environ = ["PKG_CONFIG_PATH"],
)
