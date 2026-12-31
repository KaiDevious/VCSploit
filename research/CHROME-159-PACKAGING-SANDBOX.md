# Chrome 159 packaging and Linux sandbox assessment

**Research snapshot:** 2026-12-30  
**Project:** VCSploit  
**Target:** 2021 Atari VCS, Atari OS (Debian-derived)  
**Observed browser:** Chrome/Chromium 159.0.8154.112, Linux x86_64  
**Observed kernel:** Linux 5.10.0-8-amd64  
**Firmware baseline:** InsydeH2O 1.0.24 (working assumption only)

## 1. Confirmed upstream browser release

Google's December 17, 2026 Stable Channel announcement identifies Chrome 159.0.8154.112 as the Linux stable release. The Chrome for Testing release index, checked December 30, also identifies 159.0.8154.112 as Stable and records Chromium branch position r1739869.

The exact version string reported by the Atari VCS therefore matches the contemporaneous upstream Linux stable version. This is a useful patch-baseline match, but it does **not** establish that Atari distributes an unmodified Google .deb, that every component hash is identical, or that no downstream patches are applied.

## 2. Atari OS packaging context

Atari's support documentation says the VCS uses a version of Debian Linux and supports standard 64-bit Linux software.

Collabora, which worked with Atari on the VCS operating system, describes the platform as Debian-based, built using the Apertis open-source infrastructure, using Weston as its Wayland compositor, and incorporating an officially authorized Google Chrome browser. This establishes a Debian/Apertis-derived OS context and vendor collaboration, but does not identify the exact Chrome package name, package revision, repository, launch flags, or patch set on this individual console.

A third-party Flathub packaging manifest currently references Google's official Linux package google-chrome-stable_159.0.8154.112-1_amd64.deb. That is evidence that Google's upstream Linux package is published at this version, not evidence that the Atari VCS installed that exact package.

## 3. Browser sandbox model

The Chromium Linux sandbox documentation describes a layered design. Depending on available kernel features and build configuration, Chromium can use namespaces and seccomp-BPF. Namespaces can isolate process and network views; seccomp-BPF filters system calls to reduce kernel attack surface.

The VCS operator's supplied Chrome sandbox diagnostic reported:
- PID namespaces: Yes
- Network namespaces: Yes
- Seccomp-BPF sandbox: Yes
- Seccomp-BPF TSYNC: Yes
- Yama ptrace protection (broker and non-broker): No

The operator's separate chrome://gpu diagnostic reported Sandboxed: false for the GPU process. This is a GPU-process field, not a renderer-process verdict. Chromium has multiple process roles and different sandbox policies. It is incorrect to infer that the renderer is unsandboxed from that GPU field, or to infer that every Chrome process is fully confined solely from the Layer 1 sandbox table.

Yama ptrace protection being absent is a hardening gap worth recording, but it does not by itself establish an exploitable ptrace path. The supplied evidence does not show whether other access controls prevent cross-process inspection.

## 4. What the existing evidence supports

**Supported:**
- The VCS browser reports the same Linux Chrome stable version published upstream on December 17, 2026.
- The VCS operating system is Debian-derived.
- The supplied Chrome sandbox page reports PID/network namespaces and seccomp-BPF/TSYNC enabled for the displayed sandbox layer.
- The GPU diagnostic reports the GPU process as not sandboxed.
- The VCSploit v0.1.4 tests exercised browser APIs and expected same-origin/opaque-origin behavior without demonstrating an exploit.

**Not established:**
- Exact installed Debian package name, version suffix, repository origin, or package signature.
- Whether Atari's Chrome package has downstream patches or altered build flags.
- Full renderer, utility, network, and GPU process command lines and per-process sandbox policy.
- Whether the browser executable was launched with unusual flags.
- Whether Yama is disabled globally, unavailable in the kernel, or simply not enabled for the reported configuration.
- A browser vulnerability, renderer escape, GPU escape, native execution, or OS privilege escalation.

## 5. Safe next evidence collection

The next useful evidence is operator-visible metadata, not an exploit test:

1. Open chrome://version and record the full version, executable path, profile path, and command line. Redact usernames and private paths before sharing.
2. Open chrome://sandbox and preserve the complete table, noting which sandbox layer each row belongs to.
3. Open chrome://gpu and record the GPU process sandbox line separately from renderer-related information. Do not treat GPU process status as renderer status.
4. If Atari exposes package metadata through its own settings or public documentation, record the package identity and source. Do not install packages, run shell commands, change boot flags, or alter the OS for this research.

Because the user's preferred workflow is browser-only on the VCS, no terminal-only package inspection is assumed.

## Sources

- Google Chrome Stable Channel Update, December 17, 2026: https://chromereleases.googleblog.com/2026/12/stable-channel-update-for-desktop_01147941507.html
- Chrome for Testing release index, checked December 30, 2026: https://googlechromelabs.github.io/chrome-for-testing/
- Atari Support, Operating System: https://support.atari.com/hc/en-us/articles/17386515521563-Operating-System
- Collabora, Atari VCS Debian/Apertis OS and Chrome collaboration, April 11, 2024: https://www.collabora.com/news-and-blog/news-and-events/blast-from-the-past-at-embedded-world-atari-plays-for-linux.html
- Chromium Linux Sandbox documentation: https://github.com/chromium/chromium/blob/main/sandbox/linux/README.md
- Flathub Chrome manifest (upstream package reference, not proof of Atari package identity): https://github.com/flathub/com.google.Chrome/blob/master/com.google.Chrome.yaml


## 6. Process-role interpretation of the GPU sandbox result

Chromium's architecture documentation explicitly describes the GPU process as a separate service that accesses platform graphics APIs on behalf of the renderer. The renderer is intentionally more restricted; the GPU process runs with a less restrictive sandbox policy because it needs graphics-system access. The GPU process accepts serialized graphics commands from renderer-side clients.

This provides an architectural explanation for why a GPU-process diagnostic can show a weaker or absent sandbox while the renderer remains sandboxed. It does not prove the exact Atari build's policy or eliminate GPU-process attack surface. The older Chromium GPU architecture document is explanatory background; the actual Atari process state still needs to be read from the device's own diagnostics.

Chromium's multi-process documentation also identifies separate browser, renderer, network, GPU, and utility process roles. A sandbox table should therefore be interpreted per process and per sandbox layer, not as a single on/off property for the entire browser.

## 7. Apertis release-version caution

Collabora confirms that Apertis infrastructure was used in the Atari VCS OS build. A separate Collabora post describes Apertis v2024 as Debian Bookworm-based, with a Linux 6.6-based kernel. The operator's VCS diagnostic reports Linux 5.10.0-8-amd64.

These facts do **not** establish that the console is running Apertis v2024. The kernel-version difference is a reason not to assign that release based solely on the product-family connection. The exact Atari OS/Apertis release remains unverified.

Additional sources:
- Chromium GPU process architecture: https://www.chromium.org/developers/design-documents/gpu-accelerated-compositing-in-chrome/
- Chromium multi-process architecture: https://www.chromium.org/developers/design-documents/multi-process-architecture/
- Collabora, Apertis v2024: https://www.collabora.com/news-and-blog/news-and-events/apertis-v2024-the-new-bookworm-based-release-for-industrial-embedded-devices.html


## 8. Operator-supplied chrome://version evidence

The operator supplied a chrome://version report from the target VCS. It reports:

- Product: Google Chrome 159.0.8154.112 (Official Build), x86_64.
- Revision: 320e043c27115e490236803d38a3bac84239eff5-refs/branch-heads/8154@{#3434}.
- V8: 15.9.128.73.
- OS: Linux.
- User agent: Chrome/159.0.0.0 on Linux x86_64.
- Executable path: /home/games/S9d8oFdW8umLtTUp/chrome/chrome.
- Profile path: /home/user/.config/google-chrome/Default.
- Startup URL: https://atarivcs.com.

### Displayed command line

    /home/games/S9d8oFdW8umLtTUp/chrome/chrome --enable-features=WebUIDarkMode --no-default-browser-check --force-dark-mode --autoplay-policy=no-user-gesture-required --start-maximized --ozone-platform=x11 --flag-switches-begin --flag-switches-end https://atarivcs.com

### Interpretation

- The binary identifies itself as an Official Build and reports a concrete Chromium branch-head revision. This is stronger build-identification evidence than the version string alone.
- The command line explicitly selects the X11 Ozone platform and configures dark mode, startup sizing, autoplay policy, and the initial page.
- No explicit --no-sandbox switch appears in the displayed command line. This is a useful observation, but it is not proof that all Chrome processes are sandboxed or that no other launch-time configuration affects sandboxing.
- The executable path is under /home/games/ and the profile is under /home/user/. These paths suggest a vendor-managed browser installation and user profile layout, but do not identify the Debian package, package manager, source repository, or update mechanism.
- The command line includes no visible --disable-web-security, --disable-site-isolation-trials, or --single-process switch. Absence from this displayed command line is not a complete audit of runtime configuration.
- The Variations source is reported as variations server (command line or about flags) and the seed type as Safe. Active variation IDs are present. The opaque IDs alone do not reveal which features are enabled.

The paths are recorded only as supplied evidence; no claim is made about their purpose or sensitivity.

## 9. Updated evidence assessment

The chrome://version output narrows the browser build and launch configuration, but does not resolve the exact package identity or downstream patch set. The next safe comparison is to map the reported branch-head revision to public Chromium source/release metadata and compare it with the already reported GPU and sandbox diagnostics. Do not infer process isolation solely from command-line switches.
