#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Synthetic byte fixtures only. No disk image is provisioned; no VM is run."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


CLI = Path(__file__).resolve().parents[1] / "scripts" / "installer-preflight"


class TestPreflight(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.base = Path(tmp.name).resolve()
        self.lab = self.base / "test lab"
        self.lab.mkdir(mode=0o700)
        self.disk = self.lab / "ami-test.qcow2"
        self.iso = self.base / "example.iso"
        fixture = bytearray(17 * 2048)
        fixture[32768:32775] = b"\x01CD001\x01"
        fixture[32808:32840] = b"AMI_OS_BASIC".ljust(32)
        self.iso.write_bytes(fixture)
        self.code = self.base / "code.fd"
        self.code.write_bytes(b"synthetic firmware")
        self.vars = self.base / "vars.fd"
        self.vars.write_bytes(b"synthetic variables")
        self.args = {"iso": self.iso, "edition": "basic", "disk": self.disk,
                     "sha256": hashlib.sha256(fixture).hexdigest(),
                     "ovmf-code": self.code, "ovmf-vars": self.vars}

    def invoke(self, good=False, **changes):
        argv = [sys.executable, "-B", str(CLI)]
        for key, value in {**self.args, **changes}.items():
            argv += ["--" + key, str(value)]
        run = subprocess.run(argv, capture_output=True, timeout=5, text=True,
                             env={**os.environ, "PATH": "/nonexistent"})
        self.assertEqual(run.returncode, 0 if good else 1, run.stderr)
        if not good:
            self.assertEqual(run.stdout, "")
            self.assertEqual(json.loads(run.stderr)["status"], "rejected")
            return
        return json.loads(run.stdout)

    def test_plan_never_provisions(self):
        before = {p: p.read_bytes() for p in (self.iso, self.code, self.vars)}
        result = self.invoke(good=True)
        self.assertFalse(result["execution_authorized"])
        self.assertFalse(result["publisher_signature_verified"])
        self.assertFalse(result["planned_disk"]["blank_verified"])
        self.assertEqual(result["planned_disk"]["bytes"], 32 * 1024**3)
        self.assertEqual(result["iso"]["sha256"], self.args["sha256"])
        argv = result["proposed_qemu_argv"]
        self.assertEqual(argv[argv.index("-nic") + 1], "none")
        self.assertIn(f"if=none,id=ami_target,format=qcow2,file={self.disk}", argv)
        self.assertIn("readonly=on,file=" + str(self.iso), " ".join(argv))
        self.assertNotIn(str(self.vars), " ".join(argv))
        self.assertEqual(list(self.lab.iterdir()), [])
        self.assertEqual(before, {p: p.read_bytes() for p in before})

    def test_digest_and_label(self):
        self.invoke(sha256="0" * 64)
        self.invoke(sha256="xyz")
        self.invoke(edition="server")
        self.iso.write_bytes(b"not an ISO")
        self.invoke(sha256=hashlib.sha256(self.iso.read_bytes()).hexdigest())

    def test_special_inputs(self):
        self.invoke(iso="/dev/null")
        fifo = self.base / "pipe.iso"
        os.mkfifo(fifo)
        self.invoke(iso=fifo)
        self.invoke(iso=self.lab)
        self.invoke(**{"ovmf-vars": self.code})

    def test_symlinks_and_hardlinks(self):
        alias = self.base / "alias.iso"
        alias.symlink_to(self.iso)
        self.invoke(iso=alias)
        nested = self.base / "indirect"
        nested.symlink_to(self.lab, target_is_directory=True)
        self.invoke(disk=nested / self.disk.name)
        os.link(self.iso, self.base / "second.iso")
        self.invoke()

    def test_target_must_be_absent_and_private(self):
        self.disk.symlink_to(self.base / "absent")
        self.invoke()
        self.disk.unlink()
        self.lab.chmod(0o755)
        self.invoke()
        self.lab.chmod(0o700)
        (self.lab / "unrelated.txt").write_text("leave intact")
        self.invoke()
        self.assertEqual((self.lab / "unrelated.txt").read_text(), "leave intact")

    def test_path_injection(self):
        for path in ["relative/ami-test.qcow2", "/dev/sda",
                     str(self.lab) + "/../test lab/ami-test.qcow2",
                     str(self.lab) + "/extra.qcow2"]:
            with self.subTest(path=path):
                self.invoke(disk=path)
        for name in ["foo,readonly=off.iso", "bad;name.iso", "bad\nname.iso"]:
            test = self.base / name
            test.write_bytes(self.iso.read_bytes())
            self.invoke(iso=test)


if __name__ == "__main__":
    unittest.main()
