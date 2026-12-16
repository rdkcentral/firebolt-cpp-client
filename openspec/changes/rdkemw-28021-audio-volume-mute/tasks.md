# Tasks

## 1. Contract and fixtures

- [x] 1.1 Create `openspec/specs/audio/api.yaml` (module `Audio`; type `Volume` as `unsigned`, `minimum: 0`, `maximum: 100`; methods `volume` and `mute` with `errors: [-50120]` and an example each; events `onVolumeChanged: {changes: volume}` and `onMuteChanged: {changes: mute}`; no setters, no port fields). Verify with `openspec validate --specs --strict`.
- [x] 1.2 Add `Audio.volume`, `Audio.mute`, `Audio.onVolumeChanged` and `Audio.onMuteChanged` (examples: volume 75, mute true; `Audio` in the module list) to `docs/openrpc/the-spec/firebolt-open-rpc.json`, and the two events to `docs/openrpc/the-spec/firebolt-app-open-rpc.json`, in the style of the `Network` entries. Verify both files are valid JSON (`python3 -m json.tool`) and that `JsonEngine::get_value("Audio.volume")` finds the example (the unit test in 2.2 reads it).

## 2. Interface, implementation and unit tests

- [x] 2.1 Add `include/firebolt/audio.h` (`Firebolt::Audio::IAudio`: `[[nodiscard]] Result<uint32_t> volume() const`, `[[nodiscard]] Result<bool> mute() const`, `subscribeOnVolumeChanged(std::function<void(uint32_t)>&&)`, `subscribeOnMuteChanged(std::function<void(bool)>&&)`, `unsubscribe`, `unsubscribeAll`; doc comments state the 0 to 100 range and that an OTT/STB device returns -50120). Follow `network.h` and the coding guidelines.
- [x] 2.2 Add `src/audio_impl.{h,cpp}` and `src/json_types/audio.h` (`JsonData::VolumeJson`, so volume is checked as a 32-bit unsigned from 0 to 100; mute uses the `JSON::Boolean` helper), wire `AudioInterface()` into `include/firebolt/firebolt.h` and `src/firebolt_impl.h` (member, constructor initialiser, accessor, `unsubscribeAll()`), and add `test/unit/audioTest.cpp`: value for both getters, bad response (`InvalidParams`), -50120 passed through unchanged for both getters, volume above 100 rejected (`InvalidParams`), negative or oversized volume rejected, both subscriptions, a volume event above 100 dropped, and a malformed event dropped. Verify with `./run-unit-tests.sh`.
- [x] 2.3 Check `test/unit/fireboltTest.cpp` (accessor wiring and `Disconnect()` cleanup) and extend it for `AudioInterface()` if it covers the other modules. Verify with `./run-unit-tests.sh`.

## 3. Component tests and test app

- [x] 3.1 Add `test/component/audioTest.cpp` (both getters against the fixture, both subscriptions triggered with `{"value": 75}` and `{"value": true}`, then unsubscribed), following `test/component/networkTest.cpp`. Verify with `./run-component-tests-local.sh` (needs Docker; otherwise confirm it builds and run it in CI).
- [x] 3.2 Add `test/api_test_app/apis/audioDemo.{h,cpp}` (methods `Audio.volume` and `Audio.mute`, events `Audio.onVolumeChanged` and `Audio.onMuteChanged`, patterned on the existing demos for modules with events) and register it in `test/api_test_app/main.cpp`. Verify the test app builds (`test/api_test_app/build.sh`) and lists the Audio section.

## 4. Docs

- [x] 4.1 Update `CHANGELOG.md` (Added: `Audio` module), `docs/README.md` (module list, implementation table, events table, `AudioImpl`), and `.github/instructions/coding-guidelines.instructions.md` (module count and list, modules without `json_types`, modules cleaned up in `unsubscribeAll()`, demos list). Verify by grep that no count or list still omits Audio.
- [x] 4.2 Update `openspec/Open_Questions.md` C-10: `Audio` added under RDKEMW-28021, `AudioOutput` still later. Also note that `entservices-appgateway` may not return -50120 yet (see C-12).
- [x] 4.3 Run `./lint.sh`, `./run-unit-tests.sh` and `openspec validate --specs --strict`. Verify all pass.

## Workflow follow-up

- Archive the change after review (`/openspec-archive-change`). Because the change has no delta specs, `openspec/specs/audio/api.yaml` is not merged by archive; it is created directly in task 1.1.
