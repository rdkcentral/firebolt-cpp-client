# audio Specification

## Purpose
Behaviour of the `Audio` module that its contract does not express.

## Requirements

### Requirement: Volume range is checked
`volume` and `onVolumeChanged` SHALL accept only an integer from 0 to 100 inclusive, the range the Firebolt 9 spec defines for the volume level. The client SHALL return `InvalidParams`, and no value, when `volume` is answered with a larger number, and SHALL drop an `onVolumeChanged` event that carries one, as for any malformed event. This is the exception to the common rule that platform-owned limits are not checked on responses.

#### Scenario: Volume above 100
- **WHEN** the platform answers `Audio.volume` with 101
- **THEN** the caller receives `InvalidParams`

#### Scenario: Limits are inclusive
- **WHEN** the platform answers `Audio.volume` with 0 or with 100
- **THEN** the caller receives that value

#### Scenario: Event above 100
- **WHEN** an `Audio.onVolumeChanged` event arrives with 101 and then one with 75
- **THEN** the callback is called once, with 75
