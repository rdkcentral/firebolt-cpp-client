# Firebolt® 9 Core API Specification

| Field | Value |
|---|---|
| Document status | DRAFT |
| Author | [Andrew Bennett](/display/~andrew.bennett@sky.uk) |

> **Note:** this is a draft of the latest Firebolt spec

## API versions

| API version | Link | Summary |
|---|---|---|
| internal draft |   |   |

## Interpretation

This page is an abstract, language-independent definition of the Firebolt Core API. The following terms are used:

|   | Term | Meaning |
|---|---|---|
| 1 | enum | an instance of a type that can have one of a pre-defined set of values. Typically represented by a string in JSON-RPC, but an integer in C++ |
| 2 | list of | an ordered collection of values |
| 3 | list of... unordered | an unordered collection of values |
| 4 | one of | an instance of a primitive type, such as unsigned or string, that can have one of a pre-defined set of values. Not an enum |
| 5 | monotonic | a numeric value that is greater than the last instance of that attribute |
| 6 | generic error | an error that can be returned by any method call, documented in the Errors section |
| 7 | specific error | an error that can be returned by specific methods, documented along with the method |

## Key

| Color | Meaning |
|---|---|
| Green | Approved - ready for development |
| Red | Not approved - not ready for development |

## Types

|   | Type | Definition |
|---|---|---|
| 1 | unsigned | 32-bit unsigned integer |
| 2 | double | 64-bit double-precision floating point number |

## Errors

|   | Class | Value | Name | Description | Examples |
|---|---|---|---|---|---|
| 1 | Generic | -32601 | Method not known | The method is not known to the version of Firebolt on this device | Device.foo |
| 2 | Generic | -40300 | Method not permitted | The app does not have permission to call this method |   |
| 3 | Generic | -32602 | Arguments invalid | The set of arguments is not valid |   |
| 4 | Generic | -32100 | Unspecified error | Any unexpected error | Memory allocation failure, transport failure |
| 5 | Specific | -50100 | Method not supported | A non-mandatory method that is not implemented on this device | SecureStorage.get on a non-Comcast device |
| 6 | Specific | -50110 | App state invalid | The app is not in an appropriate lifecycle state to call this method | Calling SpeechSynthesis.speak when the app is not in focus |
| 7 | Specific | -50120 | Wrong device class | The method is not appropriate for this class of device | App is incorrectly calling VideoOutput.cecState on a TV device |
| 8 | Specific | -50130 | Speech synthesis engine error | No speech synthesis engine is available or the engine rejected the request |   |

## Methods

### Accessibility

#### 1. audioDescription / onAudioDescriptionChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the audio description setting of the device

#### 2. closedCaptionsSettings / onClosedCaptionsSettingsChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enabled - bool
  - preferredLanguages - list of strings
    - [] (if not initialized)
    - list of one or more ISO 639-2/B
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns captions settings: enabled, and a list of zero or more languages in order of decreasing preference

#### 3. highContrastUI / onHighContrastUIChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the high contrast UI device setting

#### 4. voiceGuidanceSettings / onVoiceGuidanceSettingsChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enabled - bool
  - rate - double
    - 1 (normal rate)
    - 0.1 to 10 inclusive
  - navigationHints - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns voice guidance settings: enabled, rate, and verbosity

### Actions

#### 5. start

*Status: Approved — ready for development*

- **Parameters:**
  - intent - json
  - handlerAppId - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Send an intent to the platform
  - Argument is a JSON document

#### 6. intent / onIntent

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - intentId - unsigned - monotonic
  - intent - json
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the intent that was most recently received from the platform, as a JSON document. Getter is typically called by an app after transitioning to the active lifecycle state

### Advertising

#### 7. advertisingId

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - ifa - string - a UUID
  - ifa_type - string, one of
    - "dpid" - device provided ID
    - "sspid" - SSP provided ID
    - "sessionid" - session/synthetic ID
  - lmt - string, one of
    - "0"
    - "1"
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the IFA

### Audio

#### 8. volume / onVolumeChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** unsigned
- **Specific errors:** -50120 / Wrong device class
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current volume level of the device or HDMI-connected audio output device. Range is 0 to 100 inclusive
  - OTT/STB device: returns Wrong device class error

#### 9. mute / onMuteChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** -50120 / Wrong device class
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current mute state of the device or HDMI-connected audio output device. Mute is independent of current volume
  - OTT/STB device: returns Wrong device class error

### AudioOutput

#### 10. connectedPorts / onConnectedPortsChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - list of enum, unordered
    - speakers
    - spdif
    - analog
    - hdmi
    - bluetooth
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the ports into which audio output devices are connected
  - Type spdif represents coax and/or optical. On a TV device, hdmi represents ARC and eARC

### Device

#### 11. uid

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string - a UUID
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns a persistent unique UUID for the current app and device. The UUID is reset when the app or device is reset

#### 12. deviceClass

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - ott - no tuner/demod, no integrated display
    - stb - with tuner/demod, no integrated display
    - tv - possibly tuner/demod, with integrated display
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the class of the device

#### 13. uptime

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** unsigned
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the number of seconds since most recent device boot, including any time spent during deep sleep

#### 14. timeInActiveState

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** unsigned
- **Specific errors:** -50110 / App state invalid
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the number of seconds since the device transitioned to the ON power state

#### 15. chipsetId

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string - (see Chipset Id in Devices table)
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns chipset ID as a printable string, e.g. "BCM72180"

#### 16. hdr / onHdrChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - hdr10 - bool
  - hdr10Plus - bool
  - dolbyVision - bool
  - hlg - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Returns the HDR standards that are suported by the attached TV or the integral display
    - OTT/STB device: supported by the device and indicated by the EDID of the attached TV
    - TV: supported by the device

#### 17. dolbyAtmosExperienceAvailable / onDolbyAtmosExperienceAvailableChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns whether the user would get a Dolby Atmos experience if a Dolby Atmos track were to be played at this time

#### 18. manufacturer

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the manufacturer responsible for building the hardware

#### 19. brandName

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - string, either
    - "" (if not initialized)
    - 1 or more characters
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the brand name under which the device was marketed to consumers. Typically also shown on the TV bezel, device label or remote

#### 20. modelId

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the model identifier assigned to the device hardware. Typically also shown on the device label or UI

#### 21. osName

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the operating system name as defined by the operator

#### 22. osVersion

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the operating system version as defined by the operator

#### 23. firmware

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns a string that identifies the firmware image of the device

#### 24. name / onNameChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns the device friendly name. Used by network services (DIAL, Miracast, AirPlay) so that other devices can more easily identify this device during device discovery

### Discovery

#### 25. watched

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - progress - double - optional
  - completed - bool - optional
  - watchedOn - ISO 8601 date and time in UTC - optional
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Notify the platform that content has been partially or completely watched
  - progress: VOD: 0 to 0.99, live: number of seconds
  - watchedOn: "YYYY-MM-DDThh:mm:ss.sssZ"
  - agePolicy: app:adult, app:child, app:teen

### Display

#### 26. size

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - width - unsigned
  - height - unsigned
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the physical dimensions of the connected or integral display, in centimeters
  - Returns 0, 0 on a OTT/STB device when a display is not connected over HDMI
  - Typical values
    - 43" - 97, 56
    - 55" - 123, 71
    - 65" - 145, 83

#### 27. maxResolution

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - width - unsigned
  - height - unsigned
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the physical/native resolution of the connected or integral display, in pixels
  - Returns 0, 0 on a OTT/STB device when a display is not connected over HDMI
  - Typical values
    - HD Ready - 1280, 720
    - Full HD - 1920, 1080
    - UHD - 3840, 2160

#### 28. edid

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string - Base64
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the EDID (and extensions) of the connected or integral display, as a Base64 encoded string
  - Returns an empty string, "", on a OTT/STB device when a display is not connected over HDMI

#### 29. colorimetry

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - list of enum, unordered
    - bt709
    - bt2020
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ❌
- **JS:** ✅
- **Description:** Returns an unordered list of colorimetry values supported by the attached TV or integral display. Returns an empty list if no TV is attached

#### 30. videoResolutions

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - list of enum, unordered
    - 720p50
    - 720p60
    - 1080p50
    - 1080p60
    - 2160p50
    - 2160p60
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ❌
- **JS:** ✅
- **Description:** Returns an unordered list of HD video resolutions and frame rates supported by the attached TV or integral display. Returns an empty list if no TV is attached

#### 31. connected / onConnectedChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns whether the device is currently connected to an external or integrated display
  - Most apps should instead use VideoOutput.hdcp for display connectivity
  - OTT/STB device: returns true if a TV is connected over HDMI (by hot plug detect pin 19), otherwise returns false
  - TV device: returns true

### Lifecycle2

#### 32. close

*Status: Approved — ready for development*

- **Parameters:**
  - type - enum
    - deactivate
    - unload
    - killReload
    - killReactivate
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Request the platform to deactivate the app, and possibly take further action
  - type
    - deactivate - app is deactivated (if active) - typically a user closing an app
    - unload - app is deactivated (if active) and terminated - typically an app has detected an error
    - killReload - app is killed, then reloaded to paused or suspended (by policy)
    - killReactivate - app is killed, reloaded, then activated
  - window.close() maps to unload
  - window.minimize() maps to deactivate
  - Module is named Lifecycle in C++ Client Library

#### 33. state

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - initializing
    - active
    - paused
    - suspended
    - hibernated
    - terminating
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current lifecycle state of the app. The first lifecycle state that can be observed by an app/runtime is the initializing state
  - Apps/runtimes should ordinarily use state change notifications rather than this method

#### 34. onStateChanged

*Status: Approved — ready for development*

- **Parameters:**
  - List, of length one, of the lifecycle state change
    - oldState - enum
    - newState - enum
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Subscribe to/unsubscribe from lifecycle state changes. The app/runtime remains in the initializing state until the subscribe call is made to the platform
  - Notification of lifecycle state change, raised after the platform has transitioned the app/runtime to the new lifecycle state
  - Note: the list always carries exactly one lifecycle state change
  - Valid transitions
    - initializing to paused
    - initializing to suspended
    - paused to active
    - active to paused
    - paused to suspended
    - suspended to paused
    - suspended to hibernated
    - hibernated to suspended
    - any to terminating

### Localization

#### 35. country / onCountryChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - string, either
    - "" (if not initialized)
    - ISO 3166-1 alpha-2 (see Country in Devices table)
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Return the country, e.g. US, CA, GB, BE

#### 36. preferredAudioLanguages / onPreferredAudioLanguagesChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - list of strings, either
    - [] (if not initialized)
    - list of one or more ISO 639-2/B (see Secondary Audio Language in Devices table)
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** A list of zero or more languages in order of decreasing preference. Typically two languages are present. A language may be repeated in the list

#### 37. presentationLanguage / onPresentationLanguageChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - string, either
    - "" (if not initialized)
    - BCP 47 (see Presentation Languages in Devices table)
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** The presentation language of the device, e.g. en-US

#### 38. timeZone / onTimeZoneChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** string
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the current time zone in IANA format, e.g. America/New_York

### Metrics

#### 39. ready

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform that the app is minimally usable

#### 40. signIn

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Log a sign in event

#### 41. signOut

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Log a sign out event

#### 42. startContent

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string - optional
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform that your user has started content

#### 43. stopContent

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string - optional
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform that your user has stopped content

#### 44. page

*Status: Approved — ready for development*

- **Parameters:**
  - pageId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform that your user has navigated to a page or view

#### 45. error

*Status: Approved — ready for development*

- **Parameters:**
  - type - enum
    - network
    - media
    - restriction
    - entitlement
    - other
  - code - string
  - description - string
  - visible - bool
  - parameters - arg list - optional
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform of an error that has occurred in your app

#### 46. mediaLoadStart

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when setting the URL of a media asset to play, in order to infer load time

#### 47. mediaPlay

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when media playback should start due to autoplay, user-initiated play, or unpausing

#### 48. mediaPlaying

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when media playback actually starts due to autoplay, user-initiated play, unpausing, or recovering from a buffering interruption

#### 49. mediaPause

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when media playback will pause due to an intentional pause operation

#### 50. mediaWaiting

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when media playback will halt due to a network, buffer, or other unintentional constraint

#### 51. mediaSeeking

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - target - double
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when a seek is initiated during media playback

#### 52. mediaSeeked

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - position - double
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when a seek is completed during media playback

#### 53. mediaRateChanged

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - rate - double
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when the playback rate of media is changed

#### 54. mediaRenditionChanged

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - bitrate - unsigned
  - width - unsigned
  - height - unsigned
  - profile - string - optional
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when the playback rendition (e.g. bitrate, dimensions, profile, etc) is changed

#### 55. mediaEnded

*Status: Approved — ready for development*

- **Parameters:**
  - entityId - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Called when playback has stopped because the end of the media was reached

#### 56. event

*Status: Approved — ready for development*

- **Parameters:**
  - schema - uri
  - data - string
  - agePolicy - string - optional
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Inform the platform of 1st party distributor metrics
  - data parameter is a JSON document

#### 57. appInfo

*Status: Approved — ready for development*

- **Parameters:**
  - build - string
- **Returns:** None
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Inform the platform about an app's build info

### Network

#### 58. connected / onConnectedChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:** Returns whether the device has a usable network connection

#### 59. interfaces

*Status: Not approved — not ready for development*

- **Parameters:** None
- **Returns:**
  - List of one or more objects, unordered
    - name - string
    - type - enum
      - wired
      - wifi
    - protocol - enum
      - unknown
      - 100base_tx
      - 1000base_t
      - 802_11ac
      - 802_11ax
      - 802_11be
    - enabled - bool
    - connected - bool
    - preferred - bool
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns information about all physical network interfaces of the device
  - name - e.g. wlan0
  - protocol - physical layer protocol supported by the interface, set to unknown by default
  - connected - the link link layer status
  - preferred - true if the interface is used for network traffic

#### 60. interfaceStatus / onInterfaceStatusChanged

*Status: Not approved — not ready for development*

- **Parameters:** interfaceName - string
- **Returns:**
  - name - string
  - enabled - bool
  - connected - bool
  - preferred - bool
- **Specific errors:** -xxxxx / Not found
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns basic information about a network interface

#### 61. interfaceConfig / onInterfaceConfigChanged

*Status: Not approved — not ready for development*

- **Parameters:** interfaceName - string
- **Returns:**
  - List of one or more objects, unordered
    - ipv4Address - string
    - ipv4DNSAddresses - list of zero or more strings
    - ipv6Addresses - list of zero or more strings
    - ipv6DNSAddresses - list of zero or more strings
- **Specific errors:** -xxxxx / Not found
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the IP configuration of an interface

#### 62. interfaceStatistics

*Status: Not approved — not ready for development*

- **Parameters:** interfaceName - string
- **Returns:**
  - interfaceStats - object - optional
    - txPackets - unsigned | null
    - txError - unsigned | null
    - txDropped - unsigned | null
    - txFifoErrors - unsigned | null
    - txCarrierErrors - unsigned | null
    - rxPackets - unsigned | null
    - rxError - unsigned | null
    - rxDropped - unsigned | null
    - rxFifoErrors - unsigned | null
    - rxFrameErrors - unsigned | null
    - linkTxBitRate - unsigned | null
    - linkRxBitRate - unsigned | null
  - wirelessStats - object - optional
    - wirelessFrequency - unsigned | null
    - wirelessQuality - unsigned | null
    - wirelessSignal - integer | null
    - wirelessTxBitrate - unsigned | null
    - wirelessRxBitrate - unsigned | null
    - wirelessInactiveTime - unsigned | null
    - wirelessRxBytes - unsigned | null
    - wirelessRxPackets - unsigned | null
    - wirelessRxDropped - unsigned | null
    - wirelessTxBytes - unsigned | null
    - wirelessTxPackets - unsigned | null
    - wirelessTxRetries - unsigned | null
    - wirelessTxFailed - unsigned | null
    - wirelessExpectedThroughput - unsigned | null
- **Specific errors:** -xxxxx / Not found
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns statistics for a network interface
  - interfaceStats - present when an interface is connected. Attributes are set to null if not available
  - wirelessStats - present when an interface of type wifi is connected. Attributes are set to null if not available
  - wirelessFrequency - MHz
  - wirelessSignal - dBm, -96 (weakest) to 0 (strongest) inclusive
  - wirelessQuality - current SNR in dB, 0 to 96 inclusive
  - wirelessTxBitrate - Tx rate in Mbps
  - wirelessRxBitrate - Rx rate in Mbps
  - wirelessInactiveTime - time in milliseconds since last activity

#### 63. interfaceDetails / onInterfaceDetailsChanged

*Status: Not approved — not ready for development*

- **Parameters:** interfaceName - string
- **Returns:**
  - name - string
  - ssid - string - optional
  - bssid - string - optional
- **Specific errors:** -xxxxx / Not found
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns detailed information of a network interface
  - Used to convey information which may be sensitive e.g personally identifiable information
  - ssid - the SSID of the access point, provided for wifi interface type if connected
  - bssid - the BSSID of the access point, provided for wifi interface type if connected

### Presentation

#### 64. focused / onFocusedChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:** bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Whether the app is in focus, i.e. receiving key presses. Provided for those apps/runtimes that cannot use Wayland

### SpeechSynthesis

#### 65. voices / onVoicesChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - List of zero or more, unordered
    - name - string
    - lang - string - BCP 47
    - default - bool
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns a list of available voices
    - name - name of the voice as a human-readable string
    - lang - the language of the voice in BCP 47
    - default - true if the voice is the default for the language
  - An empty list is returned if a speech synthesis engine is not available, or the engine rejected the request
  - A particular voice can be repeated in the list, and a language can be repeated in the list
  - At most one voice is the default for each language

#### 66. speak

*Status: Approved — ready for development*

- **Parameters:**
  - text - string
  - lang - string - BCP 47 - optional
  - voice - string - optional
  - volume - double - optional
  - rate - double - optional
  - pitch - double - optional
  - pii - bool - optional
- **Returns:** unsigned
- **Specific errors:**
  - -50110 / App state invalid (requires: focus)
  - -50130 / Speech synthesis engine error
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Requests the system to speak an utterance. Returns an utteranceId if the request is accepted, otherwise an error is returned. A successful new request is processed asynchronously: any utterance that is currently being spoken is interrupted and notified by onUtteranceEvent( interrupted ), and events for the new request are raised using onUtteranceEvent
    - text - plain text or a well-formed SSML document
    - lang - the language of the text in BCP 47
    - voice - as returned by the voices method
    - volume - the speaking volume, 0 (lowest) to 1 (highest) inclusive
    - rate - the speaking rate, 0.1 (slowest) to 10 (fastest) inclusive
    - pitch - the speaking pitch, 0 (lowest) to 2 (highest) inclusive
    - pii - true if the text contains personally identifiable information, indicating that functionality such as logging and telemetry should be restricted, false if not set
  - For Voice Guidance, the app SHOULD either supply the text parameter as plain text and the lang parameter, or supply text as a well-formed SSML document. If text is plain text and lang is not supplied then the default speech synthesis language is used - this is not recommended usage

#### 67. cancel

*Status: Approved — ready for development*

- **Parameters:** utteranceId - unsigned
- **Returns:** None
- **Specific errors:** -50130 / Speech synthesis engine error
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Stop the utterance. If playing, audio is stopped. If synthesizing or paused, the utterance will not be played
  - Raises onUtteranceEvent( interrupted ) if the utterance was synthesizing, playing or paused
  - Returns without error in all utterance states, or if the utterance has finished

#### 68. pause

*Status: Approved — ready for development*

- **Parameters:** utteranceId - unsigned
- **Returns:** None
- **Specific errors:** -50130 / Speech synthesis engine error
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Pause the utterance. If playing, audio is stopped. If the utterance was synthesizing, playback will be prevented
  - Raises onUtteranceEvent( paused ) if the utterance was synthesizing or playing
  - Returns without error in all utterance states, or if the utterance has finished

#### 69. resume

*Status: Approved — ready for development*

- **Parameters:** utteranceId - unsigned
- **Returns:** None
- **Specific errors:**
  - -50110 / App state invalid (requires: focus)
  - -50130 / Speech synthesis engine error
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Resume an utterance. If paused, audio is resumed. If synthesizing the utterance will be played. If playing no action is taken
  - Raises onUtteranceEvent( resumed ) if the utterance had previously been paused while playing
  - Returns without error in all utterance states, or if the utterance has finished

#### 70. onUtteranceEvent

*Status: Approved — ready for development*

- **Parameters:**
  - utteranceId - unsigned
  - event - enum
    - synthesisStarting
    - playbackStarting
    - paused
    - resumed
    - completed
    - interrupted
    - networkFailed
    - synthesisFailed
    - playbackFailed
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Notifies events related to an utterance
  - Progress events
    - synthesisStarting - text to audio conversion is being started
    - playbackStarting - audio playback is being started
    - paused - utterance has been paused while playing
    - resumed - an utterance that had previously been paused while playing has resumed playing
    - completed - the utterance has completed successfully
    - interrupted - the utterance has been stopped due to a call to either the speak or cancel methods
  - Failure events
    - networkFailed - the system was unable to contact the voice synthesis backend
    - synthesisFailed - the system was unable to synthesize some or all of the utterance
    - playbackFailed - the system was unable to play some or all of the utterance

### Stats

#### 71. memoryUsage

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - userMemoryUsed - unsigned
  - userMemoryLimit - unsigned
  - gpuMemoryUsed - unsigned
  - gpuMemoryLimit - unsigned
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns information about container memory usage, in bytes

### TextToSpeech

#### 72. speak

*Status: Approved — ready for development*

- **Parameters:** text - string
- **Returns:**
  - speechid - unsigned
  - TTS_Status - 0...3
  - success - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Speak the utterance immediately. Any ongoing speech is interrupted
  - Text argument is either plain text or a well-formed SSML document
  - TTS_Status, not success attribute, to be used by caller to indicate success of call
  - 0 OK, 1 Fail, 2 not enabled, 3 invalid configuration
  - Raises onSpeechInterrupted if speaking is interrupted

#### 73. pause

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:**
  - TTS_Status - 0...3
  - success - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Pauses the utterance
  - Raises onSpeechPause if ongoing speech is paused
  - Does nothing if utterance is already paused

#### 74. resume

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:**
  - TTS_Status - 0...3
  - success - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Continue the paused utterance
  - Raises onSpeechResume if paused speech is resumed
  - Does nothing if the utterance is not paused

#### 75. cancel

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:**
  - TTS_Status - 0...3
  - success - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Stop speaking if utterance is currently being spoken
  - Raises onSpeechInterrupted if speaking was interrupted

#### 76. getSpeechState

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:**
  - speechstate - enum
    - SPEECH_PENDING
    - SPEECH_IN_PROGRESS
    - SPEECH_PAUSED
    - SPEECH_NOT_FOUND
  - TTS_Status - 0...3
  - success - bool
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the state of the utterance

#### 77. onWillSpeak

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Text to speech conversion is about to start

#### 78. onSpeechStart

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Utterance is about to be spoken

#### 79. onSpeechPause

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Ongoing speech was paused

#### 80. onSpeechResume

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Paused speech was resumed

#### 81. onSpeechComplete

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Speech completed successfully

#### 82. onSpeechInterrupted

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Speech was stopped, due to another call to speak or cancel

#### 83. onNetworkError

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Utterance failed due to network

#### 84. onPlaybackError

*Status: Approved — ready for development*

- **Parameters:** speechid - unsigned
- **Returns:** N/A
- **Specific errors:** N/A
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Utterance failed during playback

#### 85. listVoices

*Status: Approved — ready for development*

- **Parameters:** language - string - BCP 47
- **Returns:**
  - TTS_Status - 0...3
  - voices - list of one or more strings
- **Specific errors:** None
- **API version:** 8.0.0
- **Deprecated API version:** 9.0.0
- **C++17:** ✅
- **JS:** ❌
- **Description:** Returns the list of available voices as human-readable strings, e.g. "ava", "amelie", "angelica"

### VideoOutput

#### 86. resolution / onResolutionChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - width - unsigned
  - height - unsigned
  - One of
    - 720, 480
    - 720, 576
    - 1280, 720
    - 1920, 1080
    - 3840, 2160
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Returns the width and height of the video signal on the video output, in pixels. Typically used by a streaming app to determine the highest resolution of video to select
  - OTT/STB device: returns the video resolution over HDMI
  - TV device: returns the resolution of the panel

#### 87. hdcp / onHdcpChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - hdcp1.4
    - hdcp2.2
    - none
    - direct
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ✅
- **Description:**
  - Returns the current state of output protection on the video output
  - OTT/STB device: returns the negotiated HDCP version on the video output, or none if an encrypted connection has not been made between the OTT/STB device and any attached TV
  - TV device: returns direct

#### 88. cecState / onCecStateChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - active
    - inactive
    - unsupported
- **Specific errors:** -50120 / Wrong device class
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns whether the output of the OTT/STB device is actively being displayed on the TV
  - OTT/STB device: returns the current state of the HDMI CEC connection
    - active - the TV is on and the OTT/STB device is the active source
    - inactive - the TV is off or the OTT/STB device is not the active source
    - unsupported - CEC is not enabled on the TV
  - TV device: returns Wrong device class error

#### 89. refreshRate / onRefreshRateChanged

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - 0
    - 23.976
    - 24
    - 25
    - 29.97
    - 30
    - 50
    - 59.94
    - 60
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the refresh rate of the video signal on the video output, in Hz
  - OTT/STB device: returns the refresh rate, or 0 if no TV is attached
  - TV device: returns the compositor refresh rate currently used to output content to the integrated display

#### 90. colorDepth

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - 0
    - 8
    - 10
    - 12
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the video color depth being used on the video output, in bits
  - OTT/STB device: in addition, returns 0 when a display is not connected over HDMI
  - TV device: does not return 0

#### 91. colorFormat

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - ycbcr420
    - ycbcr422
    - ycbcr444
    - rgb444
    - none
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current color format of the video signal on the active video output port or integrated display
  - OTT/STB device: in addition, returns none when a display is not connected over HDMI
  - TV device: does not return none

#### 92. colorimetry

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - bt2020rgb
    - bt2020ycc
    - bt709
    - oprgb
    - none
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current colorimetry value of the video signal on the active video output port or integrated display
  - OTT/STB device: in addition, returns none when a display is not connected over HDMI
  - TV device: does not return none

#### 93. dynamicRange

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - hdr10
    - hdr10plus
    - dolbyVision
    - hlg
    - sdr
    - none
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the current dynamic range format of the video signal on the video output
  - OTT/STB device: in addition, returns none when a display is not connected over HDMI
  - TV device: does not return none

#### 94. quantizationRange

*Status: Approved — ready for development*

- **Parameters:** None
- **Returns:**
  - enum
    - limited
    - full
    - none
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ✅
- **JS:** ❌
- **Description:**
  - Returns the quantization range used on the video output
  - OTT/STB device: in addition, returns none when a display is not connected over HDMI
  - TV device: does not return none

### Window

#### 95. addKeyIntercepts

*Status: Approved — ready for development*

- **Parameters:**
  - keys - list of one or more strings, unordered
- **Returns:** None
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ❌
- **JS:** ✅
- **Description:** Adds the supplied list of keys to the set of keys that are received by this app when it is in the Active lifecycle state but not in focus. The key is represented by the JS event.key attribute defined in the Firebolt Key Codes Specification

#### 96. removeKeyIntercepts

*Status: Approved — ready for development*

- **Parameters:**
  - keys - list of one or more strings, unordered
- **Returns:** None
- **Specific errors:** None
- **API version:** 9.0.0
- **Deprecated API version:** —
- **C++17:** ❌
- **JS:** ✅
- **Description:** Removes the supplied list of keys from the set of keys that are received by this app when it is in the Active lifecycle state but not in focus. The key is represented by the JS event.key attribute defined in the Firebolt Key Codes Specification
