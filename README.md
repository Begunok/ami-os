# Ami OS

![Amiport](assets/amiport/wordmark.svg)

**One Linux system. Three editions.** Ami OS is an open-source operating system
project by Amiport. The current development line is **0.3.0-alpha.4**. It
uses Alpine Linux 3.25 and targets Intel and AMD x86-64 virtual machines.

[![View builds](assets/readme/builds.svg)](https://github.com/kittkanev/ami-os/actions/workflows/build.yml)
[![Roadmap to 2.0](assets/readme/roadmap.svg)](docs/ROADMAP-2.md)
[![Report an issue](assets/readme/report.svg)](https://github.com/kittkanev/ami-os/issues/new)
[![Design system](assets/readme/design.svg)](docs/DESIGN.md)

## Editions

| Edition | Designed for |
|---|---|
| **Basic** | Ami Desktop with Amiport Graphite, a browser, a file manager, and everyday applications. |
| **Server** | A console-only system. The Live image has no SSH server or externally reachable services by default. |
| **Business** | The same Ami Desktop, with stricter inbound firewall settings and an unprivileged Live user. Not audited or certified for production use. |

**Ami Carry** is an experimental helper for Basic and Business. Before you shut
down a Live session, it counts files in common folders so you know what to copy.
It runs locally and neither copies nor backs up files. [How Ami Carry works](labs/ami-feature/README.md).

## Try a test image

1. Open [GitHub Actions](https://github.com/kittkanev/ami-os/actions/workflows/build.yml)
   and choose a run for the version you want. An edition's ZIP appears under
   **Artifacts** only after that edition passes its BIOS and UEFI boot checks.
   You may need to sign in to GitHub. Artifacts are temporary.
2. Extract the ZIP, verify the ISO checksum against the included `SHA256SUMS`
   file, and attach the ISO to an empty 64-bit virtual machine in VirtualBox or QEMU.
   Start with 4 GB of RAM. Do not attach your physical drives or shared folders.
3. Basic and Business open a temporary desktop; Server opens a console.
   Changes are lost when you shut down. These images do not install Ami OS
   or preserve data across reboots.

Do not turn off Secure Boot on your main computer to try this alpha.
A UEFI boot test is not a Secure Boot test. The separate Secure Boot lab
does not sign the standard ISO or establish support on physical hardware.

## Build from source

Use a disposable Alpine Linux 3.25 x86-64 build VM with internet access. Run
these commands as root inside that VM, not on your everyday computer:

```sh
apk add bash alpine-keys grub grub-bios grub-efi xorriso squashfs-tools mtools
./scripts/check
./scripts/build basic
# Replace basic with server or business for the other editions.
```

The build writes the ISO, checksum, and package list to `dist/`. The images
use Alpine's signed repositories and omit the Linux binary firmware bundle
for this VM target. Ami Desktop uses KDE Plasma. Third-party components keep their own licenses and credits.

## Project links

- [Maintainer handoff: current status and next steps](HANDOFF.md)

- [Roadmap and release gates to 2.0](docs/ROADMAP-2.md) (Russian)
- [Test procedures](docs/TESTING.md) and [hardware support notes](docs/HARDWARE.md) (Russian)
- [Isolated Secure Boot lab](docs/SECURE-BOOT.md) (Russian; experimental)
- [Installer design](docs/INSTALLER-SPEC.md) and [signed-update design](docs/UPDATE-TRUST-SPEC.md) (Russian; specifications)
- [Amiport design system](docs/DESIGN.md)
- [Contributing](CONTRIBUTING.md) and [security reporting](SECURITY.md) (Russian)
- [Licenses and upstream source](COPYING.md)

The read-only [installer preflight](scripts/installer-preflight) can validate a local ISO checksum and print a VM plan. It does not create a disk, start a VM, or install Ami OS.
