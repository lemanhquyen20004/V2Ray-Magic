# GC V2Ray v1 — Neon Lime test source

This is the renamed Android source with the approved Neon Lime UI, Root/Non-Root mode label and elapsed connection display. The original mode selection and engine entry points are preserved; the circular power button calls the original toggleService. The timer starts on the first successful engine status observation in this WebView, resets when stopped, and is not a native persistent uptime counter.

## GitHub Actions (test signing)
1. Extract the ZIP. Upload the contents of GC-V2Ray-v1 (including hidden `.github` and `.gitmodules`) into your own GitHub repository, preferably a separate test repository or branch that is not named `alpha`.
2. In Actions, choose **GC V2Ray v1 - Test APK** > Run workflow. Enable Actions if necessary.
3. If successful, download the **GC-V2Ray-v1-arm64-v8a** artifact (or universal) and extract the APK. This workflow uses debug signing, not a production key. It restores exact dependency commits from original archive commit `4a539ba9ffad81a59409302e7fa0d8f14d271f85`. Original CI is retained; it may fail separately if release signing secrets are not set or gitlinks are absent.

## Local build
Requires JDK 17+, Gradle 8.9, Android SDK platform 35/build-tools 35.0.0, Android NDK, Go (version in Xray go.mod), and network access. Restore both submodules at the pinned revisions using the commands in `.github/workflows/gc-test-apk.yml`, then run `bash build.sh`.

## Validation and limitations
All WebUI JS syntax checks and i18n completeness pass locally. The ARM64 and universal APKs were built successfully and passed APK signature and integrity checks. Both use a debug signing key. Device runtime testing is pending. [Download the verified APKs](docs/README.md#download-gc-v2ray-v1-neon-lime).

Native engine sources, original run-mode logic, and package versionCode 221 are preserved from the rebranded source. The original module ID/data paths and update source are retained; do not install the root module alongside the original Magic V2Ray module, and do not use its upstream update function for this test build. Back up existing configurations. Test Non-Root first if possible.
