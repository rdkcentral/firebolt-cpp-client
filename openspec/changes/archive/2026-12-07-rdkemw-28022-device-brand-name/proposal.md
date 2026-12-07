# Proposal

## Why

Applications need to identify the consumer-facing brand under which a device is marketed. The existing `Device` API does not expose that information.

## What Changes

- Add a read-only `Device.brandName` string getter, returning an empty string when the brand name is not initialized and otherwise a non-empty brand name.
- Out of scope: setting the brand name, change notifications, or other device metadata.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

None. This adds an API contract entry to the existing `device/api.yaml`; it does not change the behavior covered by `device/spec.md`.

## Impact

- Public C++ `Device` interface and implementation.
- Existing Device API contract, focused unit/component tests, and the device demo.
