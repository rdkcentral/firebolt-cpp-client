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

#include <cstdint>
#include <firebolt/types.h>
#include <functional>

namespace Firebolt::Audio
{

class IAudio
{
public:
    virtual ~IAudio() = default;

    /**
     * @brief Returns the current volume level of the device or HDMI-connected audio output device
     *
     * @retval The volume level, 0 to 100 inclusive, or error. An OTT/STB device returns the
     *         Wrong device class error (-50120)
     */
    [[nodiscard]] virtual Result<uint32_t> volume() const = 0;

    /**
     * @brief Returns the current mute state of the device or HDMI-connected audio output device.
     *        Mute is independent of the volume
     *
     * @retval True when muted, false when unmuted, or error. An OTT/STB device returns the
     *         Wrong device class error (-50120)
     */
    [[nodiscard]] virtual Result<bool> mute() const = 0;

    /**
     * @brief Subscribe to volume changes
     *
     * @param notification : The callback function, which will be called with the new volume level
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnVolumeChanged(std::function<void(uint32_t)>&& notification) = 0;

    /**
     * @brief Subscribe to mute state changes
     *
     * @param notification : The callback function, which will be called with the new mute state
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnMuteChanged(std::function<void(bool)>&& notification) = 0;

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

} // namespace Firebolt::Audio
