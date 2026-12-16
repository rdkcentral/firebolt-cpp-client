# Tasks

## 1. API and implementation (already on the branch; verify)

- [x] 1.1 Confirm `include/firebolt/display.h` declares `connected()`, `subscribeOnConnectedChanged()`, `unsubscribe()` and `unsubscribeAll()`, and `src/display_impl.{h,cpp}` use `Display.connected` / `Display.onConnectedChanged` with `Boolean` and a `SubscriptionManager`; verify with `git diff develop -- include/firebolt/display.h src/display_impl.h src/display_impl.cpp`
- [x] 1.2 Confirm `src/firebolt_impl.h` calls `display_.unsubscribeAll()` in `FireboltAccessorImpl::unsubscribeAll()`; verify with `grep -n "display_.unsubscribeAll" src/firebolt_impl.h`
- [x] 1.3 Confirm `src/firebolt.cpp` still contains only `IFireboltAccessor::Instance()` (no leftover conflict markers or duplicate accessor class); verify with `grep -rn '^<<<<<<<\|^>>>>>>>' src include test docs` returning nothing

## 2. Tests (already on the branch; verify and fill gaps)

- [x] 2.1 Unit tests in `test/unit/displayTest.cpp` cover `connected` (fixture value, `false`, bad response), `subscribeOnConnectedChanged` with `unsubscribe`, and `unsubscribeAll` forwarding to the helper; verify with `./run-unit-tests.sh --unit-filter 'DisplayUTest.*'`
- [x] 2.2 Add a `FireboltAccessorUTest` case in `test/unit/fireboltTest.cpp` showing `Disconnect()` also calls `unsubscribeAll(&display)` on the helper (the missing-cleanup bug this change fixes); verify with `./run-unit-tests.sh --unit-filter 'FireboltAccessorUTest.*'`
- [x] 2.3 Component tests in `test/component/displayTest.cpp` cover `connected` and an `onConnectedChanged` round trip (`{ "value": false }`); verify with `./run-component-tests-local.sh`
- [x] 2.4 Run the full unit suite to confirm nothing else regressed; verify with `./run-unit-tests.sh`

## 3. Test app and OpenRPC fixtures (already on the branch; verify)

- [x] 3.1 `test/api_test_app/apis/displayDemo.cpp` lists and runs `Display.connected`; verify the test app target builds via `./build.sh +tests`
- [x] 3.2 `docs/openrpc/the-spec/firebolt-open-rpc.json` has `Display.connected` (readonly property, boolean result, no errors) and `Display.onConnectedChanged` (`listen` param, `x-subscriber-for` `Display.connected`); `firebolt-app-open-rpc.json` has the notifier; verify both parse (`python3 -m json.tool <file>`) and match the Network.connected / Network.onConnectedChanged entries in shape
- [x] 3.3 Confirm the fixture capability `xrn:firebolt:capability:display:info` is the one used by the other Display methods; verify with `grep -n "display:info" docs/openrpc/the-spec/firebolt-open-rpc.json`

## 4. Specs and docs

- [x] 4.1 Edit `openspec/specs/display/api.yaml`: add method `connected` (summary "Returns whether the device is connected to an external or integrated display", `result: boolean`, `examples: [{result: true}]`) and event `onConnectedChanged: {changes: connected}`, following `openspec/specs/network/api.yaml`; mention OTT/STB (HDMI hot plug detect) vs TV (always true) in the summary or module description; verify with `openspec validate --specs --strict`
- [x] 4.2 Update `openspec/OPEN_QUESTIONS.md` DP-2 decision to record that `connected` / `onConnectedChanged` were added under RDKEMW-28020; verify by reading the row
- [x] 4.3 Update `.github/instructions/coding-guidelines.instructions.md`: §1.2 (Display now has subscriptions and is cleaned up in `unsubscribeAll()`; adjust the "10 modules" count and the absent-modules list) and remove Display from the O-1 gap list; verify with `grep -n "display" .github/instructions/coding-guidelines.instructions.md`
- [x] 4.4 Update the `DisplayImpl` row in `docs/README.md` to mention `connected()` and `Display.onConnectedChanged`; verify by reading the row
- [x] 4.5 Add a `Display.onConnectedChanged` row to the events table in `docs/README.md` and a `Display.connected` / `onConnectedChanged` line under the unreleased `### Added` in `CHANGELOG.md`; verify by reading both

## 5. Integration check

- [x] 5.1 Run `./run-unit-tests.sh`, `./run-component-tests-local.sh` and `./lint.sh` once the `FireboltTransport` dependency is available; verify all pass and `git status` shows only the intended files (done with equivalent Docker builds against Transport `develop`: 310/310 unit, 113/113 component, lint OK; the pinned 1.1.13 release lacks `setResumeListener`, so the repo scripts cannot build `develop` as-is)

## Workflow follow-up

- Open the PR against `develop` after review, then archive this change (`openspec archive`); `api.yaml` is not merged by archive, so 4.1 must land in the PR.
