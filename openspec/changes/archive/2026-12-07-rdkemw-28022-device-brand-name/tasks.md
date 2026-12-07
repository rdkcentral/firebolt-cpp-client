# Tasks

## 1. API contract

- [x] 1.1 Add `brandName` to `openspec/specs/device/api.yaml` as a string getter, documenting the consumer-facing marketed brand and examples for both an empty uninitialized value and a non-empty value; add the method to the hand-maintained primary OpenRPC fixture and verify with `openspec validate --specs --strict`.

## 2. C++ client API

- [x] 2.1 Add `brandName()` to `IDevice` and `DeviceImpl`, implement the `Device.brandName` request, and add unit tests for non-empty and empty strings plus invalid response types; verify with `./run-unit-tests.sh`.

## 3. Integration

- [x] 3.1 Add component-test coverage and expose `Device.brandName` in the device demo; verify with `./run-component-tests.sh`.
