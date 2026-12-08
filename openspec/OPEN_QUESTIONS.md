# Open Questions for review

Only issues that are still unresolved or not yet fully addressed are listed here. Resolved issues have been removed.

How to review: for each row write a decision, then the specs or the code are updated:
- **Fix** the implementation or OpenRPC (say how)
- **Intended**: document the current behaviour as a requirement
- **Drop**: remove the unused item
- **Later**: leave open

Evidence labels: **code** = `src/` or `include/`, **json** = `docs/openrpc/the-spec/firebolt-open-rpc.json`, **test** = unit/component tests, **fb9** = `Firebolt9SpecNov.md`.

**Source of truth:** `Firebolt9SpecNov.md` is authoritative for everything. The OpenRPC JSON files are outdated, are not maintained any more and will be removed after this change; differences from them are not issues.

**Not verified:** the unit and component tests added or changed for resolved items could not be run locally (the pinned transport package is not available). Run them in CI.

## Cross-cutting (all modules)

| ID | What was found | Question | Decision |
|---|---|---|---|
| C-7 | **fb9** answers most of the JS comparison: `Display.colorimetry` and `Display.videoResolutions` are C++17 ❌ (JS only), so their absence here is correct. `Device.chipsetId`, `timeInActiveState` and the extra `VideoOutput` methods are C++17 ✅ (JS ❌), so they are correct. But `Device.brandName` and `Device.modelId` are C++17 ✅ and **missing** from this client (see D-4). `setOsName`/`setOsVersion` are not in fb9 at all (see D-3). | Open, later: `Device.brandName` and `Device.modelId` will be added later. `setOsName`/`setOsVersion` are intentionally kept as testing-only extensions. |
| C-10 | **fb9** lists modules `Audio` (`volume`/`onVolumeChanged`, `mute`/`onMuteChanged`) and `AudioOutput` (`connectedPorts`/`onConnectedPortsChanged`) as Approved and C++17 ✅. This repo has no header, implementation, spec or test for either. They also use the specific error -50120 (Wrong device class on OTT/STB). | Open, later: the `Audio` and `AudioOutput` modules will be added later. |
| C-12 | **fb9** defines specific errors -50100 (not supported), -50110 (app state invalid), -50120 (wrong device class), -50130 (speech engine error). The client has no handling or tests for them; it only passes the transport error through. | Is passing them through unchanged the intended rule? | Decided: yes, pass through unchanged (the codes come from the platform). Unit tests cover -50110 and -50130. Open: platform gap, since `entservices-appgateway` never sends -50110, -50120 or -50130; a Jira ticket is drafted for it. |

## TextToSpeech (`text-to-speech`)

| ID | What was found | Question | Decision |
|---|---|---|---|
| TTS-11 | The plugin returns `TTS_Status` 4 (`TTS_NO_ACCESS`) from `TextToSpeech.speak` when the app is not allowed to speak after `setACL`. **fb9** defines `TTS_Status` as 0...3 only. | Should fb9 add 4, or should the platform stay within 0...3? | Client side done: `TTS_Status` is passed through as any unsigned integer, so the caller sees 4 with `success` false instead of `InvalidParams`. Open: the fb9 / platform discrepancy needs an owner decision. |

## Device

| ID | What was found | Question | Decision |
|---|---|---|---|
| D-4 | **fb9** lists `Device.brandName` (string, "" if not initialized), `Device.modelId` (string) and `Device.manufacturer` (string) as Approved and C++17 ✅. They are missing from `IDevice` and from `openspec/specs/device`. | Add `brandName`, `modelId` and `manufacturer`? | Not now. No change. |
| D-5 | **fb9** says `timeInActiveState` can return the specific error -50110 (App state invalid). Nothing in the client or tests covers it (see C-12). | Covered by C-12. | Client side done: errors pass through unchanged, documented and tested (see C-12). Open: the platform never returns -50110 for `Device.timeInActiveState`; needs a platform change that defines when the app state is invalid. |

## Display

| ID | What was found | Question | Decision |
|---|---|---|---|
| DP-2 | **fb9** lists `Display.connected` / `onConnectedChanged` (bool) as Approved and C++17 ✅. It is missing from `IDisplay`. | Add `connected` and its event? | Added under RDKEMW-28020: `IDisplay::connected()` and `subscribeOnConnectedChanged()`; the accessor now also releases Display subscriptions in `unsubscribeAll()`. |

## Found while restructuring the specs

| ID | What was found | Question | Decision |
|---|---|---|---|
| C-13 | Only `Lifecycle.close` (`CloseType`) and `Metrics.error` (`ErrorType`) reject an enum argument that holds no defined value. `AgePolicy` arguments (`Discovery.watched`, every `Metrics` call) are not checked. The common spec therefore says enum arguments are checked only where a module spec says so. | Check `AgePolicy` too, so the rule can become general? | |
| SS-5 | `SpeechSynthesis.voices()` and its event return `std::pmr::vector<Voice>`; every other list in the API is `std::vector`. The spec records it as `cpp_result`. | Intended, or change to `std::vector`? | |
| AC-4 | `IActions` has `subscribeOnIntentChanged`, a default method that calls `subscribeOnIntent`. It is not in **fb9** and no test uses it, so the spec does not mention it. | Keep it as a documented alias, or remove it? | |
