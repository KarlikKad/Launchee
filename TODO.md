# LivingDeck project checklist

This is the working checklist for remaining release and maintenance tasks.

## Next up

- [x] Back up invalid `apps.json` and `settings.json` without overwriting the
      originals, and document how to restore the timestamped backup.
- [x] Add CI checks that build the app and run the JSON tests on every pull request
      and push to `master`.
- [x] Verify that multiple controllers share the cursor and continue working
      after disconnect/reconnect.
- [x] Add AppStream metadata (application ID, summary, categories, launchable,
      licenses, and release information).
- [x] Capture and add application screenshots to the AppStream metadata.

## Reliability and testing

- [ ] Add tests for settings changes, legacy settings migration, and save failures.
- [ ] Add tests for app configuration saving and filesystem error handling.
- [ ] Exercise malformed theme JSON and report skipped theme files clearly.
- [ ] Add CI build/test jobs for Arch, Debian, Fedora, and the AppImage.
- [ ] Check package contents and dependencies in CI, including desktop file and icon.
- [ ] Document supported SDL controller mappings and any known limitations.

## User experience

- [ ] Add configurable controller bindings and a way to restore defaults.
- [ ] Improve analog-stick dead-zone and repeat behavior.
- [ ] Add app search/filter, favorites, and user-controlled ordering.
- [ ] Make launch failures easier to understand in the UI.
- [ ] Add a first-run screen and explain how to add the first app.
- [ ] Add an in-app version/about screen and update guidance.

## Distribution and maintenance

- [ ] Evaluate Flathub packaging and sandbox permissions.
- [ ] Submit the AppImage to the AppImageHub community catalog. Its listing can
      help users discover LivingDeck without browsing the source repository;
      it links to the official release download rather than hosting files.
- [ ] Document how to verify release artifact checksums and signatures.
- [x] Embed GitHub Release zsync update information in new AppImages and publish
      the `.zsync` sidecar.
- [x] Start fresh installs with a light theme while preserving existing theme
      selections and legacy theme-index settings.
- [ ] Keep dependency versions, packaging metadata, and release notes current.

## Completed

- [x] Build Arch, Debian, RPM, and AppImage release artifacts with GitHub Actions.
- [x] Publish packages in GitHub Releases without debug-symbol packages.
- [x] Use the MIT License and document it in the README.
- [x] Support multiple controllers sharing the same cursor, including reconnects.
- [x] Validate app-list JSON without discarding the previous list or overwriting
      an invalid file.
- [x] Add automated tests for app-list JSON validation.
- [x] Reject invalid settings JSON and preserve existing settings in memory and
      on disk.
- [x] Keep support for the legacy two-number settings format.
- [x] Add automated settings JSON tests.
- [x] Test app and settings JSON save/load round trips and write failures in CI.
- [x] Verify multi-controller input and controller reconnect behavior.
- [x] Add AppStream metadata and install it with each package format.

## Deferred

- [ ] AUR publication and CachyOS package request. Deferred because account
      registration is currently unavailable; revisit if that changes.
