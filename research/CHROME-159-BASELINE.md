# Atari VCS / Chrome 159 security baseline

**Research snapshot:** 2026-12-30  
**Project:** VCSploit  
**Target:** 2021 Atari VCS (AMD Ryzen Embedded R1606G / Radeon Vega 3)  
**Firmware assumption:** InsydeH2O BIOS 1.0.24 (user-reported latest; not independently verified)  
**Browser evidence:** Google Chrome / Chromium 159.0.8154.112 on Linux x86_64  
**OS/kernel evidence:** Debian-based Atari OS; Linux 5.10.0-8-amd64

## Executive result

The recorded browser build, **159.0.8154.112**, matches Google's December 17, 2026 stable Linux release. That release includes 16 security fixes. The advisory describes the affected versions as versions *prior to* 159.0.8154.112. Therefore, the listed December 17 vulnerabilities are not evidence of a vulnerability in the exact reported build; this build is the stated fixed version.

This is a version-based assessment, not a live vulnerability scan. It does not prove the console is free of other vulnerabilities, confirm the currently running process has restarted into the reported build, or establish that Atari's Chromium package has no vendor-specific changes.

## Relevant December 17, 2026 advisory

Google's stable-channel release note lists 16 security fixes:

- **CVE-2026-155242 — Critical, FileAPI:** use-after-free.
- **CVE-2026-155243 — High, XML:** use-after-free.
- **CVE-2026-155244 — High, Downloads:** incorrect authorization.
- **CVE-2026-155245 — High, Paint:** use-after-free.
- **CVE-2026-155246 — High, WebUI:** missing authorization.
- **CVE-2026-155247 — High, Prerender:** use-after-free.
- **CVE-2026-155248 — High, FileSystem:** use-after-free.
- **CVE-2026-155249 — High, Media:** buffer overflow.
- **CVE-2026-155250 — High, Storage:** improper state validation.
- **CVE-2026-155251 — High, Interstitials:** synchronization issue.
- **CVE-2026-155252 — High, Scroll:** integer overflow.
- **CVE-2026-155253 — High, Browser:** use-after-free.
- **CVE-2026-155254 — High, Layout:** use-after-free.
- **CVE-2026-155255 — High, TrustedWebActivities:** non-equivalent data transformation.
- **CVE-2026-155256 — Medium, Animation:** UI misrepresentation.
- **CVE-2026-155257 — Low, Scroll:** incorrect authorization.

NVD's entry for CVE-2026-155242 explicitly states that versions before 159.0.8154.112 are affected and identifies 159.0.8154.112 as the fixed threshold. No proof-of-concept or exploit reproduction is part of this project.

## Browser and sandbox evidence already collected

The operator's v0.1.4 VCSploit report recorded:

- Chrome/Chromium 159.0.8154.112, Linux x86_64.
- WebGL2 available; AMD Ryzen Embedded R1606G Radeon Vega Gfx through ANGLE/OpenGL.
- WebGPU API exposed, but adapter request returned none.
- crossOriginIsolated false; SharedArrayBuffer unavailable.
- Bounded JavaScript, WebAssembly, worker, WebGL, messaging, structured-clone, Web Crypto, Blob URL, iframe-origin, Permissions Policy, and DOM event checks passed.
- The sandboxed iframe test demonstrated the expected opaque-origin boundary for that test; it is not a process-sandbox escape test.
- Permissions Policy reported 77 feature names; this is not 77 granted permissions.

Separate operator-supplied Chrome diagnostics showed PID and network namespaces and Seccomp-BPF/TSYNC enabled in the Layer 1 sandbox table. Yama ptrace protection was reported absent. The GPU diagnostic page showed "Sandboxed: false" for the GPU process. That GPU-process status must not be confused with renderer sandbox status: Chrome uses distinct process roles, and the Layer 1 sandbox evidence is separate.

## Interpretation and limits

1. **No browser entry point has been established.** The v0.1.4 tests are capability and boundary diagnostics, not vulnerability tests.
2. **The December 17 Chrome fixes are a patch baseline.** They do not establish that any of those issues can be reproduced on this console.
3. **GPU process sandbox status needs careful interpretation.** A GPU process reported as unsandboxed is a configuration observation, not proof of arbitrary file access, code execution, or a route from a web renderer to the operating system.
4. **BIOS 1.0.24 is a working assumption only.** The user reports never having performed recovery and says the console is up to date. The BIOS version has not been independently read from firmware setup.
5. **The OS build and browser package relationship is not established.** A Chrome version string alone does not identify downstream patches or Atari-specific packaging.

## Safe next research steps

- Preserve the exact browser version and confirm it again after a normal browser restart.
- Compare the VCS browser package's public version/build metadata with the upstream Linux Chrome release baseline, without downloading or installing binaries on the console.
- Continue documenting process-role and sandbox observations from Chrome's own diagnostic pages; do not infer renderer status from GPU-process fields.
- Prefer source review, vendor advisories, and non-destructive regression checks over crafted pages or memory-corruption tests.

## Sources

- Google Chrome Stable Channel Update, December 17, 2026: https://chromereleases.googleblog.com/2026/12/stable-channel-update-for-desktop_01147941507.html
- NIST NVD, CVE-2026-155242: https://nvd.nist.gov/vuln/detail/CVE-2026-155242
- Chrome for Testing release-channel listing (stable Linux version snapshot): https://googlechromelabs.github.io/chrome-for-testing/
