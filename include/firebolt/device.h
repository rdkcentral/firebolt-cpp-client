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

namespace Firebolt::Device
{
// Enums
/**
 * @brief DeviceClass The device class
 */
enum class DeviceClass
{
    STB, ///< With tuner/demod, no integrated display
    OTT, ///< No tuner/demod, no integrated display
    TV,  ///< Possibly tuner/demod, with integrated display
};

// Types

/**
 * @brief Which HDR formats are supported
 */
struct HDRFormat
{
    bool hdr10;       ///< HDR10
    bool hdr10Plus;   ///< HDR10+
    bool dolbyVision; ///< Dolby Vision
    bool hlg;         ///< HLG (Hybrid Log-Gamma)
};

class IDevice
{
public:
    virtual ~IDevice() = default;

    /**
     * @brief Returns chipset ID as a printable string, e.g. "BCM72180"
     *
     * @retval The chipset id string or error
     */
    [[nodiscard]] virtual Result<std::string> chipsetId() const = 0;

    /**
     * @brief Get the class of the device
     *
     * @retval The class property or error
     */
    [[nodiscard]] virtual Result<DeviceClass> deviceClass() const = 0;

    /**
     * @brief Get the operating system name as defined by the operator
     *
     * @retval The OS name string or error
     */
    [[nodiscard]] virtual Result<std::string> osName() const = 0;

    /**
     * @brief Set the operating system name
     *
     * @note  Extension for testing only. Not part of the Firebolt 9 specification; applications must not rely on it.
     *
     * @retval The status
     */
    [[nodiscard]] virtual Result<void> setOsName(const std::string& osName) = 0;

    /**
     * @brief Get the operating system version as defined by the operator
     *
     * @retval The OS version string or error
     */
    [[nodiscard]] virtual Result<std::string> osVersion() const = 0;

    /**
     * @brief Set the operating system version
     *
     * @note  Extension for testing only. Not part of the Firebolt 9 specification; applications must not rely on it.
     *
     * @retval The status
     */
    [[nodiscard]] virtual Result<void> setOsVersion(const std::string& osVersion) = 0;

    /**
     * @brief Get a string that identifies the firmware image of the device
     *
     * @retval The firmware image string or error
     */
    [[nodiscard]] virtual Result<std::string> firmware() const = 0;

    /**
     * @brief Returns the HDR standards that are supported by the attached TV or the integral display
     *
     * An OTT or STB device reports the formats that both it and the attached TV (according to its EDID) support;
     * a TV device reports the formats it supports.
     *
     * @retval The HDR format capabilities or error
     */
    [[nodiscard]] virtual Result<HDRFormat> hdr() const = 0;

    /**
     * @brief Returns the number of seconds since the device transitioned to the ON power state
     *
     * @retval The time in seconds or error. The platform may answer with the specific error -50110 (app state
     *         invalid); the client passes any platform error through unchanged.
     */
    [[nodiscard]] virtual Result<uint32_t> timeInActiveState() const = 0;

    /**
     * @brief Returns a persistent unique UUID for the current app and device.  The UUID is reset when the app or device is reset
     *
     * @retval The uid string or error
     */
    [[nodiscard]] virtual Result<std::string> uid() const = 0;

    /**
     * @brief Returns number of seconds since most recent device boot, including any time spent during deep sleep
     *
     * @retval The uptime in seconds or error
     */
    [[nodiscard]] virtual Result<uint32_t> uptime() const = 0;

    /**
     * @brief Subscribe to HDR format changes
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnHdrChanged(std::function<void(const HDRFormat&)>&& notification) = 0;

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

    /**
     * @brief Returns whether the user would get a Dolby Atmos experience if a Dolby Atmos track were played at this
     *        time
     *
     * @retval True if so, false if not, or error
     */
    [[nodiscard]] virtual Result<bool> dolbyAtmosExperienceAvailable() const = 0;

    /**
     * @brief Subscribe to Dolby Atmos experience availability changes
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnDolbyAtmosExperienceAvailableChanged(std::function<void(bool)>&& notification) = 0;

    /**
     * @brief Returns the device friendly name
     *
     * Network services (DIAL, Miracast, AirPlay) use it so that other devices can identify this device during
     * discovery.
     *
     * @retval The device name string or error
     */
    [[nodiscard]] virtual Result<std::string> name() const = 0;

    /**
     * @brief Subscribe to device friendly name changes
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnNameChanged(std::function<void(const std::string&)>&& notification) = 0;

    /**
     * @brief Returns the brand name under which the device was marketed to consumers
     *
     * Typically also shown on the TV bezel, device label or remote.
     *
     * @retval The brand name string, "" if not initialized, or error
     */
    [[nodiscard]] virtual Result<std::string> brandName() const = 0;
};

} // namespace Firebolt::Device
