# Proposal

## Why

The Firebolt 9 Updated Spec (Display, "connected / onConnectedChanged") lists `Display.connected` and its event `Display.onConnectedChanged` as Approved and C++17 ✅. `IDisplay` does not expose them (OPEN_QUESTIONS DP-2, coding-guidelines O-1), so C++ apps cannot read or observe display connectivity.

## What Changes

- Add `Display.connected` (no params, returns boolean, no specific errors) as `IDisplay::connected()`.
- Add `Display.onConnectedChanged` as `IDisplay::subscribeOnConnectedChanged()`, with `unsubscribe(id)` and `unsubscribeAll()` on `IDisplay`.
- `FireboltAccessorImpl` releases Display subscriptions in its `unsubscribeAll()` helper, like every other module with events.
- Add unit tests, component tests, a test-app (`displayDemo`) entry and the OpenRPC fixtures in `docs/openrpc/the-spec/`.
- Record the API in `openspec/specs/display/api.yaml` and close DP-2 and the Display part of O-1.

The code, tests, demo and OpenRPC edits are already on `feature/RDKEMW-28020v0` (cherry-picked commit "RDKEMW-28020 : Add display connection status APIs", plus the `display_.unsubscribeAll()` integration fix). This change finishes the spec side and verifies the rest.

No behaviour rule changes: the method and event are fully described by `api.yaml`, so `skip_specs` is set instead of a delta spec.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None. Only `openspec/specs/display/api.yaml` changes (contract, not behaviour).

## Impact

- Public API: `include/firebolt/display.h` (additive; no breaking change).
- Code: `src/display_impl.{h,cpp}`, `src/firebolt_impl.h`.
- Tests and fixtures: `test/unit/displayTest.cpp`, `test/component/displayTest.cpp`, `test/api_test_app/apis/displayDemo.cpp`, `docs/openrpc/the-spec/firebolt-open-rpc.json`, `firebolt-app-open-rpc.json`.
- Docs: `openspec/specs/display/api.yaml`, `openspec/OPEN_QUESTIONS.md` (DP-2), `.github/instructions/coding-guidelines.instructions.md` (§1.2 subscription list, O-1), `docs/README.md` (`DisplayImpl` description).

## Out of scope

- `VideoOutput.hdcp` and the other Display-adjacent spec entries not marked C++17 ✅.
- Other gaps listed in O-1 (Device `manufacturer`/`brandName`/`modelId`, Network interface APIs).
- Any change to `edid`, `size`, `maxResolution`.
