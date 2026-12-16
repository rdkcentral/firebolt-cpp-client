/**
 * Copyright 2026 Comcast Cable Communications Management, LLC
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <firebolt/types.h>

#include <functional>
#include <string>
#include <vector>

namespace Firebolt::TextToSpeech
{
/**
 * @brief State of a speech request
 */
enum class SpeechState
{
    PENDING = 0,     ///< Waiting to be spoken
    IN_PROGRESS = 1, ///< Being spoken
    PAUSED = 2,      ///< Paused
    NOT_FOUND = 3,   ///< No speech with that ID
};

// Types
// Firebolt 9: 0 OK, 1 Fail, 2 not enabled, 3 invalid configuration. The platform also sends 4 (no access, when the
// app is not allowed to speak after setACL). The client does not interpret the value; callers use it, not `success`,
// to judge the call.
using TTSStatus = uint32_t;
using SpeechId = uint32_t;

/**
 * @brief Result of pause, resume and cancel
 */
struct TTSStatusResponse
{
    TTSStatus ttsStatus; ///< Judge the call by this value, not by success
    bool success;        ///< Do not rely on it; use ttsStatus
};

/**
 * @brief Payload of every TextToSpeech event
 */
struct SpeechIdEvent
{
    SpeechId speechId; ///< The speech request, as returned by speak()
};

/**
 * @brief Result of listVoices
 */
struct ListVoicesResponse
{
    TTSStatus ttsStatus;             ///< Judge the call by this value
    std::vector<std::string> voices; ///< Names of the voices, for example ava
};

/**
 * @brief Result of speak
 */
struct SpeechResponse
{
    SpeechId speechId;   ///< Identifies this speech request
    TTSStatus ttsStatus; ///< Judge the call by this value, not by success
    bool success;        ///< Do not rely on it; use ttsStatus
};

/**
 * @brief Result of getSpeechState
 */
struct SpeechStateResponse
{
    SpeechState speechState; ///< State of the speech request
    TTSStatus ttsStatus;     ///< Judge the call by this value, not by success
    bool success;            ///< Do not rely on it; use ttsStatus
};

/**
 * @brief Text to speech
 *
 * @note Deprecated since Firebolt 9; use SpeechSynthesis::ISpeechSynthesis
 */
class ITextToSpeech
{
public:
    virtual ~ITextToSpeech() = default;

    /**
     * @brief Get the list of Text to speech voices supported by the platform
     *
     * @param[in] language : Request language as a BCP 47 locale tag (for example, "en-US")
     *
     * @retval The list of voices supported for the language, or InvalidParams if language is not a valid BCP 47 tag
     */
    [[nodiscard]] virtual Result<ListVoicesResponse> listVoices(const std::string& language) const = 0;

    /**
     * @brief Speak the uttered text using the TTS engine. It is spoken immediately and any ongoing speech is
     *        interrupted
     *
     * @param[in] text : Plain text or a well-formed SSML document to be converted to speech
     * @param[in] callsign : Optional application call sign. Required if setACL was called before speak.
     * @param[in] language : Optional language of the text as a BCP 47 tag
     * @param[in] voice : Optional voice identifier returned by listVoices
     * @param[in] volume : Optional speaking volume, decimal string from 0 to 1 (default 1)
     * @param[in] rate : Optional speaking rate, decimal string from 0.1 to 10 (default 1)
     * @param[in] pitch : Optional speaking pitch, decimal string from 0 to 2 (default 1; not currently supported)
     *
     * @retval Result for Speak, or InvalidParams if language, volume, rate or pitch is malformed or out of range
     */
    [[nodiscard]] virtual Result<SpeechResponse>
    speak(const std::string& text, std::optional<std::string> callsign = std::nullopt,
          std::optional<std::string> language = std::nullopt, std::optional<std::string> voice = std::nullopt,
          std::optional<std::string> volume = std::nullopt, std::optional<std::string> rate = std::nullopt,
          std::optional<std::string> pitch = std::nullopt) const = 0;
    /**
     * @brief Pauses the speech for given speech id. Raises onSpeechPause; does nothing if already paused
     *
     * @param[in] speechId : Identifier for the speech call
     *
     * @retval Result for Pause
     */
    [[nodiscard]] virtual Result<TTSStatusResponse> pause(SpeechId speechId) const = 0;

    /**
     * @brief Resumes the speech for given speech id. Raises onSpeechResume; does nothing if not paused
     *
     * @param[in] speechId : Identifier for the speech call
     *
     * @retval Result for Resume
     */
    [[nodiscard]] virtual Result<TTSStatusResponse> resume(SpeechId speechId) const = 0;

    /**
     * @brief Cancels the speech for given speech id. Raises onSpeechInterrupted if it was being spoken
     *
     * @param[in] speechId : Identifier for the speech call
     *
     * @retval Result for cancel
     */
    [[nodiscard]] virtual Result<TTSStatusResponse> cancel(SpeechId speechId) const = 0;

    /**
     * @brief Returns the current state of the speech request.
     *
     * @param[in] speechId : Identifier for the speech call
     *
     * @retval Result for speech state
     */
    [[nodiscard]] virtual Result<SpeechStateResponse> getSpeechState(SpeechId speechId) const = 0;

    /**
     * @brief Triggered when the text to speech conversion is about to start. It
     *        provides the speech ID, generated for the text input given in the speak
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnWillSpeak(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Triggered when the speech starts.
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnSpeechStart(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Triggered when the ongoing speech pauses.
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnSpeechPause(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Triggered when any paused speech resumes.
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnSpeechResume(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Triggered when the speech completes.
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnSpeechComplete(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Triggered when the current speech is interrupted either by a next
     *        speech request, by calling cancel or by disabling TTS, when speech is in
     *        progress.
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnSpeechInterrupted(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Utterance failed due to network
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnNetworkError(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Utterance failed during playback
     *
     * @param[in]  notification : The callback function
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnPlaybackError(std::function<void(const SpeechIdEvent&)>&& notification) = 0;

    /**
     * @brief Remove subscriber from subscribers list. This method is generic for
     *        all subscriptions
     *
     * @param[in] id : The subscription id
     *
     * @retval The status
     */
    virtual Result<void> unsubscribe(SubscriptionId id) = 0;

    /**
     * @brief Remove all active subscriptions from subscribers list.
     */
    virtual void unsubscribeAll() = 0;
};
} // namespace Firebolt::TextToSpeech
