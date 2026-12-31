# Atari OS build 20250512.072359.production — recovery-image research

## Target observed on-device

- Atari OS build string: `20250512.072359.production`
- Chrome-reported Linux kernel release: `5.10.0-8-amd64`
- Chrome version: `159.0.8154.112`
- Hardware: Atari VCS (AMD Ryzen Embedded R1606G / Radeon Vega)

The build string is the user's observed production build identifier. It is not, by itself, a Debian package version or proof of the kernel source revision.

## Official recovery-image lead

Atari's official VCS FAQ says the latest Atari OS image is linked from its “Atari OS Image” section. The link resolves through an AWS API endpoint:
`https://shyiqzyoz0.execute-api.us-east-1.amazonaws.com/`

Atari's installation article describes the image as `atari-flasher-ab-upgrade.img` and documents writing it to a USB drive and booting the VCS recovery process. This is a recovery/reflash procedure, not a safe read-only inspection method. Do not reflash the research console merely to obtain package metadata.

Official references:
- https://support.atari.com/hc/en-us/articles/17386497018011-Atari-VCS-FAQ
- https://support.atari.com/hc/en-us/articles/21406735862683-Installing-Atari-OS
- https://support.atari.com/hc/en-us/articles/17386515521563-Operating-System

The official FAQ's current image link is dynamic and the linked AWS endpoint was not inspectable through the available research browser. No image filename, checksum, image build identifier, kernel package version, or manifest was verified from the binary in this investigation. In particular, it has **not** been established that the currently linked image is the exact `20250512.072359.production` image installed on the target.

## CVE-2021-41073 relevance

Debian Bullseye's `linux` package fixed CVE-2021-41073 in version `5.10.46-5`. The target's `5.10.0-8-amd64` release string does not reveal the Debian package revision and therefore cannot establish whether the fix is present.

Current assessment: **unconfirmed**. The build date and kernel ABI string are useful fingerprints, but not patch-level evidence.

## Safe next evidence

1. Obtain the exact recovery image matching `20250512.072359.production` from Atari or a trusted archive, without flashing the target.
2. Verify its checksum and inspect the image offline for package database/manifest metadata (especially the exact `linux-image-5.10.0-8-amd64` package version and kernel build string).
3. If the exact image cannot be obtained, request the kernel package revision or build manifest from Atari support.
4. Keep the on-device console unchanged until the image identity and metadata are verified.

Do not infer package patch status from the build date, the `uname -r`-style release string, Chrome component versions, or GPU/sandbox diagnostics.
