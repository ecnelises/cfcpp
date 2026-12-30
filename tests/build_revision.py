#!/usr/bin/env python3
"""Verify the generated revision across incremental builds and source archives."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def check(cmake, git):
    project = Path(__file__).resolve().parents[1]
    with tempfile.TemporaryDirectory(prefix="cfcpp revision ") as directory:
        root = Path(directory)
        source = root / "checkout"
        scripts = source / "cmake"
        scripts.mkdir(parents=True)
        shutil.copyfile(project / "cmake/revision.cmake", scripts / "revision.cmake")
        shutil.copyfile(project / ".gitattributes", source / ".gitattributes")
        # The test can itself run from an archive with an expanded marker.
        (scripts / "archive-revision.txt").write_text("$Format:%H$\n", encoding="ascii")
        (source / "CMakeLists.txt").write_text("""\
cmake_minimum_required(VERSION 3.28)
project(check_revision NONE)
include(cmake/revision.cmake)
add_custom_command(OUTPUT consumer
  COMMAND "${CMAKE_COMMAND}" -E copy "${CFCPP_REVISION_HEADER}" consumer
  DEPENDS "${CFCPP_REVISION_HEADER}" VERBATIM)
add_custom_target(sample ALL DEPENDS consumer)
add_dependencies(sample cfcpp_revision)
""", encoding="utf-8")
        # Keep the disposable repository independent of an enclosing Git hook.
        env = {k: v for k, v in os.environ.items() if not k.startswith("GIT_")}
        env.update(GIT_CONFIG_NOSYSTEM="1", GIT_CONFIG_GLOBAL=os.devnull,
                   GIT_AUTHOR_NAME="Test Fixture", GIT_COMMITTER_NAME="Test Fixture",
                   GIT_AUTHOR_EMAIL="test@example.invalid", GIT_COMMITTER_EMAIL="test@example.invalid")

        def run(*cmd):
            return subprocess.check_output(cmd, cwd=source, env=env, text=True).strip()

        def configure(path, name):
            out = root / name
            run(cmake, "-S", path, "-B", out, "-G", "Ninja")
            return out

        def verify(out, revision):
            run(cmake, "--build", out)
            consumer = out / "consumer"
            assert consumer.read_text(encoding="ascii").strip() == f'#define CFCPP_REVISION "{revision}"'
            return consumer.stat().st_mtime_ns

        run(git, "init", "-q")
        run(git, "add", ".")
        run(git, "commit", "-qm", "Initial sources")
        first = run(git, "rev-parse", "HEAD")
        out = configure(source, "build")
        stamp = verify(out, first)
        assert verify(out, first) == stamp
        run(git, "commit", "-qm", "Next revision", "--allow-empty")
        second = run(git, "rev-parse", "HEAD")
        assert second != first
        verify(out, second)
        run(git, "checkout", "-q", "--detach", first)
        verify(out, first)
        archive = root / "source.zip"
        run(git, "archive", "--format=zip", "-o", archive, second)
        unpacked = source / "archive"
        shutil.unpack_archive(archive, unpacked)
        verify(configure(unpacked, "archive build"), second)
        shutil.copyfile(scripts / "archive-revision.txt", unpacked / "cmake/archive-revision.txt")
        verify(configure(unpacked, "unversioned build"), "unknown")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--git", default="git")
    args = parser.parse_args()
    check(args.cmake, args.git)
