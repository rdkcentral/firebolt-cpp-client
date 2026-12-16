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

namespace Firebolt::Display
{
// Enums

/**
 * @brief Width and height of a display: centimeters from size(), pixels from maxResolution()
 */
struct DisplaySize
{
    uint32_t width;
    uint32_t height;
};
// Types

class IDisplay
{
public:
    virtual ~IDisplay() = default;

    /**
     * @brief Returns the EDID (and extensions) of the connected or integral display, as a Base64 encoded string
     *
     * @retval The Base64 encoded EDID, or an empty string on an OTT/STB device when a display is not connected over
     *         HDMI, or error
     */
    [[nodiscard]] virtual Result<std::string> edid() const = 0;

    /**
     * @brief Returns the physical/native resolution of the connected or integral display, in pixels

        Returns 0, 0 on a OTT/STB device when a display is not connected over HDMI

        Typical values

        HD Ready - 1280, 720
        Full HD - 1920, 1080
        UHD - 3840, 2160
     *
     * @retval The display resolution (width and height in pixels) or error
     */
    [[nodiscard]] virtual Result<DisplaySize> maxResolution() const = 0;

    /**
     * @brief Returns the physical dimensions of the connected or integral display, in centimeters

        Returns 0, 0 on a OTT/STB device when a display is not connected over HDMI

        Typical values

        43" - 97, 56
        55" - 123, 71
        65" - 145, 83
     *
     * @retval The display size (width and height in centimeters) or error
     */
    [[nodiscard]] virtual Result<DisplaySize> size() const = 0;

    /**
     * @brief Returns whether the device is connected to an external or integrated display
     *
     * Most apps should use VideoOutput.hdcp for display connectivity. OTT/STB devices report whether a TV is connected
     * over HDMI; TV devices always report connected.
     *
     * @retval The connection state or error
     */
    [[nodiscard]] virtual Result<bool> connected() const = 0;

    /**
     * @brief Subscribe to display connection changes
     *
     * @param notification The callback invoked when the display connection state changes
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnConnectedChanged(std::function<void(bool)>&& notification) = 0;

    /**
     * @brief Remove a subscription
     *
     * @param id The subscription id
     * @retval The status
     */
    virtual Result<void> unsubscribe(SubscriptionId id) = 0;

    /**
     * @brief Remove all active subscriptions
     */
    virtual void unsubscribeAll() = 0;
};

} // namespace Firebolt::Display
