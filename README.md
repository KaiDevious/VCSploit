# VCSploit

**Atari VCS browser security diagnostics — v0.1.4**

VCSploit is a browser-only research page for recording browser capabilities and selected security controls in the Atari VCS Chrome environment.

## v0.1.4 test coverage

- Same-page MessageChannel structured-clone round trip
- Structured-clone ArrayBuffer transfer and ownership verification
- Web Crypto SHA-256 digest operation on a fixed local test string
- Temporary Blob URL fetch and content verification, with URL revocation
- Sandboxed iframe origin-boundary check using an opaque-origin frame; the frame is removed immediately
- Permissions Policy introspection where the browser exposes the API (no permission requests)
- Same-page synthetic DOM event dispatch

These checks exercise normal browser isolation and API behavior. They are not exploit attempts and do not test for or bypass Chrome sandbox vulnerabilities.

## v0.1.3 test coverage

- WebGL supported-extension names and a tiny built-in vertex/fragment shader compile-and-link check
- Bounded WebAssembly memory test: one 64 KiB page, edge-byte read/write, then growth to two pages (maximum four)
- Two temporary Web Workers started concurrently and immediately terminated after their responses
- WebGL capability limits: maximum texture size, viewport dimensions, renderbuffer size, and exposed extension count
- Browser version parsed from the user-agent string, with User-Agent Client Hints where supported
- Approximate JavaScript heap information where the non-standard Performance Memory API is exposed
- Network Information API estimates where exposed (no network probe)
- Manual evidence field for operator-supplied `chrome://version`, `chrome://gpu`, and `chrome://sandbox` observations; included in the copied report only and not uploaded or persisted

- JavaScript execution and a tiny in-memory WebAssembly compile/execute test
- Temporary Blob-backed Web Worker round trip
- Service Worker API availability (does not register a worker)
- Web Crypto, Fetch, and Streams API availability
- WebGL/WebGL2 context creation and renderer information where exposed
- WebGPU API and adapter availability (does not request a GPU device)
- Secure-context, cross-origin isolation, and SharedArrayBuffer status
- Content Security Policy meta-element presence
- Same-origin HEAD inspection of selected response security headers
- Temporary localStorage/sessionStorage write-read-delete checks
- IndexedDB and Cache API availability (does not create a database/cache)
- Storage estimate, File System Access API availability
- WebSocket, WebRTC, WebTransport, and media-device API availability (no connections or device access)
- Permissions API and browser-reported states for geolocation, notifications, camera, and microphone (queries only; no prompts)
- User agent, platform, display, timing, concurrency, and device-memory hints

## Deploy

GitHub Pages should publish from **main / root**.

Expected URL: https://kaidevious.github.io/VCSploit/

## Run on the Atari VCS

1. Open the published URL in Chrome.
2. Let the tests finish, or select **Run all diagnostics**.
3. Select **Copy report** if clipboard access works; otherwise copy or transcribe the visible report.
4. Share the report for interpretation.

## Safety and interpretation

This is a diagnostic suite, **not an exploit or jailbreak**.

- JavaScript, WebAssembly, and Web Workers run within browser security boundaries.
- API presence or a successful test does not demonstrate a vulnerability, sandbox escape, native code execution, root access, or console compromise.
- The suite does not probe localhost, private-network hosts, ports, or unrelated origins.
- It does not open WebSocket/WebRTC/WebTransport connections, access cameras/microphones, trigger permission prompts, register service workers, create IndexedDB databases/caches, download files, or execute native code.
- Storage tests use a temporary key and remove it immediately.
- The WebGPU test may request an adapter for capability reporting, but does not request a GPU device or submit work.
- The response-header test makes one same-origin HEAD request to this page only.
- Browser-reported version, hardware, and renderer values may be reduced, masked, or unavailable.

A browser diagnostic cannot establish that an exploit exists. Any future vulnerability investigation needs a reproducible, version-specific issue affecting the exact installed browser build and must remain authorized and non-destructive.

## Version history

### 0.1.4
- Added bounded same-page messaging, structured-clone transfer, Web Crypto, Blob URL, sandboxed iframe, Permissions Policy, and DOM event tests.

### 0.1.3
- Added WebGL extension enumeration and a minimal shader compile/link test.
- Added a bounded WebAssembly memory read/write/growth check.
- Added a two-worker concurrency and termination check.

### 0.1.2
- Added WebGL capability-limit reporting.
- Added browser version and optional User-Agent Client Hints reporting.
- Added optional JavaScript heap and network-connection hints.
- Added a manual evidence field for Chrome internal diagnostic pages. The page cannot inspect Chrome processes, Linux namespaces, seccomp, or Yama directly.

### 0.1.1
- Expanded runtime, worker, graphics, security-header, storage, permission, and communication API diagnostics.
- Added WebGPU adapter availability check without requesting a device.
- Added local text report generation and copy support.

### 0.1.0
- Initial browser diagnostics for JavaScript, WebAssembly, WebGL, WebGPU API presence, secure context, and cross-origin isolation.
