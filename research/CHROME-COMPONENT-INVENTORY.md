# Chrome component inventory — Atari VCS

**Research snapshot:** 2026-12-30  
**Project:** VCSploit  
**Target browser:** Google Chrome 159.0.8154.112, Linux x86_64  
**Evidence source:** Operator-supplied `chrome://components` observations.

## Summary

The operator reported 22 Chrome components as **Up-to-date**. The separately reported `chrome_root_store` component has version **45**; its status was not included in the supplied snippet.

These are component-updater versions, not the Linux kernel version or Debian package revision. “Up-to-date” means the component page reported that status at observation time; it does not independently prove that every component is secure or that all components are identical to upstream Google builds.

## Operator-supplied component versions

| Component | Version | Reported status |
|---|---:|---|
| Actor Safety Lists | 9.8200.9609 | Up-to-date |
| Amount Extraction Heuristic Regexes | 4 | Up-to-date |
| Captcha Providers | 8.5419.4434 | Up-to-date |
| Certificate Error Assistant | 7 | Up-to-date |
| CRLSet | 11032 | Up-to-date |
| Crowd Deny | 2026.11.16.121 | Up-to-date |
| File Type Policies | 159.0.8152.0 | Up-to-date |
| Hyphenation | 120.0.6050.0 | Up-to-date |
| Indigo | 2026.9.23.0 | Up-to-date |
| MEI Preload | 1.1.0.3 | Up-to-date |
| OnDeviceHeadSuggest | 20251024.824731831.14 | Up-to-date |
| Optimization Guide Geolocation Permission Predictions | 2026.12.16.1601 | Up-to-date |
| Optimization Guide On DeviceModels Manifest | 1.20261214.2 | Up-to-date |
| Optimization Hints | 805 | Up-to-date |
| Origin Trials | 1.0.0.20 | Up-to-date |
| PKI Metadata | 1868 | Up-to-date |
| Safety Tips | 3092 | Up-to-date |
| Subresource Filter Rules | 9.74.0 | Up-to-date |
| Trust Token Key Commitments | 2026.10.12.1 | Up-to-date |
| WASM TTS Engine | 20261221.1 | Up-to-date |
| Widevine Content Decryption Module | 4.10.3112.0 | Up-to-date |
| Zxcvbn Data Dictionaries | 3 | Up-to-date |
| chrome_root_store | 45 | Status not supplied |

## Security interpretation

- CRLSet, PKI Metadata, Certificate Error Assistant, and Chrome Root Store relate to certificate trust and certificate-status handling.
- File Type Policies relates to Chrome's handling of file types.
- Subresource Filter Rules and Safety Tips provide browser safety/filtering data.
- Widevine is a protected-media component; its version is not evidence about kernel security.
- The component list does not disclose the installed Debian package revision, kernel configuration, downstream patches, or whether a kernel CVE is fixed.
- No vulnerability is established by these component versions.

## Next research question

The kernel release string previously observed is `5.10.0-8-amd64`. Determine the exact Atari OS kernel package revision and its patch status for CVE-2021-41073. Do not infer patch status from the release string alone. The operator has no terminal access, so future evidence collection must use browser-visible diagnostics, Atari GUI settings, or authoritative public vendor/package metadata.
