# Proposal

## Why

The Firebolt 9 Updated Spec lists the `Audio` module (`volume` / `onVolumeChanged`, `mute` / `onMuteChanged`) as Approved and C++17 ✅. The client has no header, implementation, spec or test for it (Open Question C-10).

## What Changes

- New module `Audio`, reached with `IFireboltAccessor::AudioInterface()`:
  - `Audio.volume` returns the volume as `unsigned`, 0 to 100, and `Audio.onVolumeChanged` delivers the new value (`{"value": 75}`).
  - `Audio.mute` returns the mute state as `boolean` (true = muted), and `Audio.onMuteChanged` delivers the new value (`{"value": true}`).
  - Both getters can fail with -50120 (Wrong device class) on an OTT/STB device. The client passes it through unchanged, as the common spec already requires.
- `Audio` joins the modules released by `Disconnect()` (`unsubscribeAll()`).
- Unit tests, component tests and an `Audio` section in the API test app.
- New contract `openspec/specs/audio/api.yaml`. `Audio.volume`, `Audio.mute` and their events are added to the OpenRPC files in `docs/openrpc/the-spec/` that the tests read.
- Docs follow the code: `CHANGELOG.md`, `docs/README.md`, the module list in `.github/instructions/coding-guidelines.instructions.md`, and Open Question C-10.

The common spec already covers error pass-through and `unsigned` response checks. The one exception to its rule that platform-owned limits are not checked on responses is the volume range: the Firebolt 9 spec defines it as 0 to 100 inclusive, so `openspec/specs/audio/spec.md` makes the client reject a larger volume with `InvalidParams`. The change has no delta specs (`skip_specs: true`); `api.yaml` and `spec.md` are created directly. `openspec/specs/metrics/spec.md` is not affected.

## Out of scope

- Setting volume or mute (the Firebolt 9 Updated Spec defines no setters).
- Any audio port parameter or field, and `AudioOutput` (`connectedPorts` / `onConnectedPortsChanged`), which stays open under C-10.
- The legacy OpenRPC file `firebolt-open-rpc--legacy.json`.

## Capabilities

### New Capabilities

None (api.yaml only; see above).

### Modified Capabilities

None.

## Impact

- Public API: new `include/firebolt/audio.h` and `IFireboltAccessor::AudioInterface()` (additive; it is appended at the end of `IFireboltAccessor`, after `VideoOutputInterface()`, so existing vtable slots do not move, and applications that implement the accessor must add the method).
- Code: `src/audio_impl.{h,cpp}`, `src/firebolt_impl.h`, `include/firebolt/firebolt.h`, and `src/json_types/audio.h` for the volume type (0 to 100).
- Tests and fixtures: `test/unit/audioTest.cpp`, `test/component/audioTest.cpp`, `test/api_test_app/apis/audioDemo.{h,cpp}` and `main.cpp`, the two OpenRPC files.
- Dependencies: none. The platform may not return -50120 yet (see C-12); that is a platform matter.
