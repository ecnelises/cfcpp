"""Create the complete target header snapshot for the browser Worker."""
import hashlib
import json
from pathlib import Path
import sys

from request import ROOT, stdlib_paths


def pack(dest, revision):
    files = [{"path": name, "utf8": (ROOT / name).read_bytes().decode("utf8")}
             for name in sorted(stdlib_paths())]
    data = json.dumps(files, separators=(",", ":"), ensure_ascii=False).encode()
    digest = hashlib.sha256(data).hexdigest()
    manifest = {"schema": "cfcpp.resources/1", "revision": revision, "sha256": digest,
                "bytes": len(data), "files": len(files)}
    (dest / f"lib-{digest}.json").write_bytes(data)
    (dest / "pack.json").write_text(json.dumps(manifest) + "\n", encoding="utf8")


if __name__ == "__main__":
    pack(Path(sys.argv[1]), Path(sys.argv[2]).read_text().split('"')[1])
