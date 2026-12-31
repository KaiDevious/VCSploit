# VCSploit

**Atari VCS browser diagnostics — v0.1.0**

VCSploit is an experimental, browser-only research page for collecting basic browser capability information from the Atari VCS Chrome environment.

## Current build

The static site is `index.html`. It runs the following checks locally in the browser:

- JavaScript execution
- WebAssembly compile + execute test (a tiny in-memory module that returns `42`)
- WebGL context availability
- WebGPU API presence (without requesting a GPU device)
- Secure-context status
- SharedArrayBuffer and cross-origin isolation availability
- Browser user-agent, platform, language, and online status

No external JavaScript libraries, analytics, remote scripts, or third-party services are used.

## Deploy with GitHub Pages

1. Open **Settings → Pages** in this repository.
2. Under **Build and deployment**, choose **Deploy from a branch**.
3. Select branch **main** and folder **/(root)**, then save.
4. Wait for the Pages deployment to finish.

Expected site URL: https://kaidevious.github.io/VCSploit/

If the repository's Pages settings are already configured, the site should publish from the latest commit automatically.

## Atari VCS test procedure

1. Open the published site in Chrome on the Atari VCS.
2. Let the diagnostics run automatically, or select **Run diagnostics**.
3. Record the PASS / AVAILABLE / NOT PRESENT results.
4. Select **Copy report** if clipboard access is available. Otherwise, report the visible results manually.

## Safety and limitations

This is a diagnostic page, **not an exploit or jailbreak**.

- JavaScript and WebAssembly execute inside Chrome's renderer sandbox.
- A successful WebAssembly test does not imply native Linux code execution.
- This page does not scan localhost, private-network hosts, or ports.
- It does not attempt a sandbox escape, privilege escalation, persistence, or firmware modification.
- It does not download or execute files.
- Browser-reported user-agent and platform values can be reduced or altered by Chrome.

Any future vulnerability research should use a reproducible, version-specific vulnerability affecting the exact installed browser build and should avoid destructive changes to the console.

## Version history

### 0.1.0
- Initial responsive diagnostic page.
- Added JavaScript, WebAssembly, WebGL, WebGPU, secure-context, and shared-memory checks.
- Added local text report and copy action.
