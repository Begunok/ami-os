<p align="center"><img src="assets/amiport/logo-mark.svg" width="96" alt="Amiport"></p>

# Ami OS

An open-source operating system project by Amiport. The current development
line is **0.3.0-alpha.4**: Live images for x86-64 virtual machines built on
Alpine Linux 3.25. Installation, updates and recovery are planned, not built.

## Editions

| Edition | Designed for |
|---|---|
| **Basic** | Ami Desktop (KDE Plasma, Amiport Graphite), a browser, a file manager and everyday apps. |
| **Server** | Console-only system. No SSH or externally reachable services by default. |
| **Business** | Ami Desktop with stricter inbound firewall rules and an unprivileged Live user. Not audited or certified. |

## Tracks

| Track | Status |
|---|---|
| Live images (Alpine userspace, Linux kernel) | Alpha, VM only |
| [Ami kernel](labs/kernel/README.md) | Experiment: GDT, IDT and timer interrupts; QEMU run pending in CI |
| Installer, signed updates, recovery | Specifications only |
| Secure Boot | Isolated lab only |

## Try and build

Build only inside a disposable Alpine 3.25 x86-64 VM, as root:

```sh
apk add bash alpine-keys grub grub-bios grub-efi xorriso squashfs-tools mtools
./scripts/check
./scripts/build basic   # or server, business
```

Images are Live-only: changes are lost on shutdown. Do not attach physical
drives, and do not disable Secure Boot on your main computer.

## Documentation

- [Maintainer handoff](HANDOFF.md)
- [Roadmap to 2.0](docs/ROADMAP-2.md), [testing](docs/TESTING.md), [hardware](docs/HARDWARE.md)
- [Installer spec](docs/INSTALLER-SPEC.md), [update trust spec](docs/UPDATE-TRUST-SPEC.md), [Secure Boot lab](docs/SECURE-BOOT.md)
- [Design system](docs/DESIGN.md), [brand assets](docs/BRAND.md), [contributing](CONTRIBUTING.md), [security](SECURITY.md), [licenses](COPYING.md)
