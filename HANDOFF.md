# Ami OS engineering handoff

**For the next maintainer or coding agent.** Start here, then read
[README.md](README.md) and [the release gates](docs/ROADMAP-2.md). This is
project context, not a request to resume working automatically.

## Product decisions

- **Amiport** is the project/company brand; **Ami OS** is the product;
  **Ami Desktop** is the user-facing name of its graphical session.
- Editions: **Basic** and **Business** use the branded desktop. **Server**
  is headless. Business has stricter inbound network rules and no privileged
  live user; it is not audited, certified, or ready for production.
- Keep the everyday interface branded. Alpine Linux, KDE Plasma, SDDM and
  Linux remain real upstream components. Retain their technical identifiers,
  functional interfaces, source links, licenses and attribution. Do not fork
  or rename their executables solely for branding. Preserve recognizable
  third-party application names.
- The public README and Amiport website are in English. Project guides can
  be in Russian. Do not change the website's audience or publish a release
  without an explicit request and applicable checks.

## Repository and current candidate

Repository: [kittkanev/ami-os](https://github.com/kittkanev/ami-os).
Current candidate: **0.3.0-alpha.4**,
[build commit bc9cda6](https://github.com/kittkanev/ami-os/commit/bc9cda6f3864d2fb04777eb73a1df6303cb0adef),
[Actions run 49010499430](https://github.com/kittkanev/ami-os/actions/runs/49010499430).
The docs-only handoff commit does not replace that build commit or certify a
new artifact. Verify the run before describing the candidate as usable.

Snapshot recorded **2026-12-12, UTC**:

| Evidence | Status at handoff |
|---|---|
| 0.2.0-alpha.1, [run 49008311728](https://github.com/kittkanev/ami-os/actions/runs/49008311728) | All three ISO images passed QEMU BIOS and UEFI. This was the old Xfce baseline, not the current desktop. |
| 0.3.0-alpha.2, [run 49008897676](https://github.com/kittkanev/ami-os/actions/runs/49008897676) | Server passed BIOS and UEFI. Basic/Business built but timed out in BIOS; they did not reach UEFI testing. Last serial output was loop-device attachment. That does not establish a root cause. |
| 0.3.0-alpha.3, [run 49010044206](https://github.com/kittkanev/ami-os/actions/runs/49010044206) | Server passed. The SDDM readiness fix targets the actual live user instead of the bypassed greeter. Recheck the desktop logs; the cause of the earlier timeout is not proven. |
| 0.3.0-alpha.4, [run 49010499430](https://github.com/kittkanev/ami-os/actions/runs/49010499430) | New branded console, desktop descriptor and credits page. Local source checks passed. The full VM matrix had not finished at the time of writing. |
| Secure Boot | The lab exists. No factory-key or physical machine support is verified. The regular ISO is not signed for Secure Boot. |
| Installer and updates | Specifications and a read-only preflight only. No disk installation, signed updater, persistence, recovery, or stable 2.0 implementation. |

A test run is tied to one commit. Do not carry successful artifacts or claims
across builds, editions, or firmware modes. GitHub Actions artifacts expire;
a successful run is not a permanent public release.

## How the system fits together

- `profiles/common.list` is the package baseline: Alpine Linux **3.25**,
  x86-64, OpenRC, `linux-lts`, and `linux-firmware-none` for the VM target.
  `scripts/build` uses Alpine's signed main/community repositories. This is
  not a from-scratch distro or an Alpine-independent package ecosystem.
- `profiles/basic` brings up eudev, D-Bus, elogind, SDDM, Plasma and KWin on
  Wayland. Business inherits Basic, then applies its own profile.
  `profiles/server` has no desktop; its sample web service is inactive by
  default and binds only to loopback when started.
- `config/live-init` finds read-only ISO media, mounts its SquashFS and creates a
  RAM-backed OverlayFS, then switches to OpenRC. It does not install or persist
  files. Keep this distinction visible before anyone uses the image.
- `scripts/build` assembles an Ami-branded GRUB menu, `/etc/issue`, `/etc/motd`,
  `os-release`, icon and package manifest. Keep `ID_LIKE=alpine` and upstream
  metadata needed by tools; do not rewrite packaging identifiers.
- `config/ami-session-name` creates a display-name-only copy of Plasma's
  actual session file. SDDM reads it from
  `/usr/local/share/ami/wayland-sessions` under the same `plasma.desktop`
  basename. Preserve `Exec`, `TryExec`, and `DesktopNames=KDE`: the latter
  is used for desktop autostart and is not the user-facing product label.
  Product naming and upstream credits meet in **About Ami OS**.
- `profiles/business` applies nftables before bringing up the network.
  The Live demo uses a temporary non-admin local session, not a real
  workstation authentication policy. Do not enable a shared remote login.
- `labs/ami-feature` contains Ami Carry: local file counts in common folders,
  no content inspection, upload, copy, backup, or shutdown interception.
  `scripts/ami-hardware` reports CPU/sysfs data read-only; it does not change
  power settings, update microcode, or establish physical compatibility.

## Build and verification

Use a **disposable Alpine 3.25 x86-64 build VM/container**. Root and mounts
are needed for the build, not for launching a tested ISO. Never use your
everyday machine or attach a physical disk to a test VM.

```sh
./scripts/check
python3 -B tests/test-installer-preflight.py -v
sudo ./scripts/build basic
./scripts/smoke dist/ami-os-$(cat VERSION)-basic-x86_64.iso basic bios
./scripts/smoke dist/ami-os-$(cat VERSION)-basic-x86_64.iso basic uefi
```

Substitute `server` or `business` for additional tests. A build creates ISO,
package list and checksums; it is not itself a boot test. CI runs
[.github/workflows/build.yml](.github/workflows/build.yml). A normal boot
check waits for `AMI_BOOT_OK` with the correct edition; capture the version
as well. Desktop checks require both real Plasma and KWin processes
under the live user. Business checks also require its firewall. The
`AMI_SMOKE_FAIL ... check=...` line can identify a failed guest check;
failed CI jobs can upload serial diagnostics. A timeout without the marker
is inconclusive, not proof of an SDDM or firewall defect.

Local checked behavior: source checks, Ami Carry fixtures, hardware parser
fixtures, branded session fixture (metadata changes but not launch keys),
and six installer-preflight fixture tests. No physical PC, full GUI
acceptance, multi-hour memory testing, real installation, or update rollback
was certified. For a desktop test, inspect the actual session in QEMU:
launch desktop apps, exercise both keyboard layouts, check the panel,
wallpaper, greeting, and About launcher. Test Basic and Business separately.

## Secure Boot, installer, and next work

- [Secure Boot lab](docs/SECURE-BOOT.md): separate owner-key UKI, isolated
  OVMF variables, no changes to host firmware. A successful lab must
  verify the signed path and both negative cases; a timeout is not proof
  of signature rejection. Keep private keys out of Git and logs.
- [Installer specification](docs/INSTALLER-SPEC.md):
  VM-only first, isolated blank disk, explicit target confirmation,
  cancellation before any writes, and boot without the Live ISO.
  `scripts/installer-preflight` only prints a read-only VM plan;
  it never starts QEMU, creates a disk or authenticates a publisher.
- [Signed updates and rollback](docs/UPDATE-TRUST-SPEC.md):
  design only. Do not claim A/B updates, rollback, persistence, or
  recovery until the implementation passes the negative test cases.
- [UI design](docs/DESIGN.md), [hardware](docs/HARDWARE.md),
  [test details](docs/TESTING.md), [license/source policy](COPYING.md).

**Suggested first step when the owner resumes the project:** open
[run 49010499430](https://github.com/kittkanev/ami-os/actions/runs/49010499430).
If any desktop check failed, use the exact failing stage and serial evidence
to produce one narrow fix in a branch and rerun BIOS/UEFI. If all three pass,
verify the visible Plasma session and branding independently before moving
to the VM-only installer. Do not bypass these tests by just renaming a tag
or changing the version to 2.0.

For the owner to copy into a new agent chat:

> Continue Ami OS from kittkanev/ami-os. Read HANDOFF.md first, verify the
> current Actions results and focus on the next unchecked release gate.
> Keep product branding and upstream attribution as documented.
