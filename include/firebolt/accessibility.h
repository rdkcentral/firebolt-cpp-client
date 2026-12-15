/**
 * Copyright 2025 Comcast Cable Communications Management, LLC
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

namespace Firebolt::Accessibility
{

/**
 * @brief The closed captions settings of the device
 */
struct ClosedCaptionsSettings
{
    bool enabled;                                ///< Whether closed captions are enabled by default
    std::vector<std::string> preferredLanguages; ///< ISO 639-2/B codes, most preferred first; [] if not initialized
};

/**
 * @brief The voice guidance settings of the device
 */
struct VoiceGuidanceSettings
{
    bool enabled;         ///< Whether voice guidance is enabled by default
    double rate;          ///< Speech rate, 0.1 to 10; 1 is the normal rate
    bool navigationHints; ///< Whether voice guidance includes additional navigation hints
};

class IAccessibility
{
public:
    virtual ~IAccessibility() = default;

    /**
     * @brief Returns the audio description setting of the device
     *
     * @retval The audio description setting state or error
     */
    [[nodiscard]] virtual Result<bool> audioDescription() const = 0;

    /**
     * @brief Subscribe to audio description setting changes
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnAudioDescriptionChanged(std::function<void(bool)>&& notification) = 0;

    /**
     * @brief Returns captions settings: enabled, and a list of zero or more languages in order of decreasing preference
     *
     * @retval ClosedCaptionsSettings or error
     */
    [[nodiscard]] virtual Result<ClosedCaptionsSettings> closedCaptionsSettings() const = 0;

    /**
     * @brief Subscribe to closed captions settings changes
     *
     * @param notification : The callback function, which will be called with the new setting
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnClosedCaptionsSettingsChanged(std::function<void(const ClosedCaptionsSettings&)>&& notification) = 0;

    /**
     * @brief Returns the high contrast UI device setting
     *
     * @retval The high contrast UI setting or error
     */
    [[nodiscard]] virtual Result<bool> highContrastUI() const = 0;

    /**
     * @brief Subscribe to high contrast UI setting changes
     *
     * @param notification : The callback function, which will be called with the new setting
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnHighContrastUIChanged(std::function<void(bool)>&& notification) = 0;

    /**
     * @brief Returns voice guidance settings: enabled, rate, and verbosity
     * @retval VoiceGuidanceSettings or error
     */
    [[nodiscard]] virtual Result<VoiceGuidanceSettings> voiceGuidanceSettings() const = 0;

    /**
     * @brief Subscribe to voice guidance settings changes
     *
     * @param notification : The callback function, which will be called with the new setting
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnVoiceGuidanceSettingsChanged(std::function<void(const VoiceGuidanceSettings&)>&& notification) = 0;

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

} // namespace Firebolt::Accessibility
