"""Probe the native test directory independently of the target filesystem."""
from pathlib import Path
from tempfile import TemporaryDirectory


def denied_links(tmp=None):
    denied = []
    with TemporaryDirectory(dir=tmp) as work:
        root = Path(work)
        (root / "file").touch()
        try:
            (root / "sym").symlink_to(".", target_is_directory=True)
        except OSError as error:
            if error.winerror != 1314:  # ERROR_PRIVILEGE_NOT_HELD
                raise
            denied.append("symlink")
        try:
            (root / "alias").hardlink_to(root / "file")
        except OSError as error:
            if error.winerror != 5:  # ERROR_ACCESS_DENIED
                raise
            denied.append("hardlink")
    return tuple(denied)


def link_defines(denied):
    return ["-DTEST_DENY_" + kind.upper() for kind in denied]
