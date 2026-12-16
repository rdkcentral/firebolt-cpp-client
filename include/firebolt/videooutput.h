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
//
#ifndef FIREBOLT_VIDEOOUTPUT_H
#define FIREBOLT_VIDEOOUTPUT_H

#include <firebolt/types.h>
#include <functional>
#include <string>
#include <vector>

namespace Firebolt::VideoOutput
{
/**
 * @brief Whether the output of this device is being displayed on the TV
 */
enum class CecStateValue
{
    Active,      ///< The TV is on and this device is the active source
    Inactive,    ///< The TV is off or this device is not the active source
    Unsupported, ///< CEC is not enabled on the TV
};

/**
 * @brief Color depth in bits
 */
enum class ColorDepthValue
{
    D0,  ///< No display connected over HDMI (OTT or STB only)
    D10, ///< 10 bits
    D12, ///< 12 bits
    D8,  ///< 8 bits
};

/**
 * @brief Color format of the video signal
 */
enum class ColorFormatValue
{
    None,     ///< No display connected over HDMI (OTT or STB only)
    Rgb444,   ///< RGB 4:4:4
    Ycbcr420, ///< YCbCr 4:2:0
    Ycbcr422, ///< YCbCr 4:2:2
    Ycbcr444, ///< YCbCr 4:4:4
};

/**
 * @brief Dynamic range format of the video signal
 */
enum class DynamicRangeValue
{
    DolbyVision, ///< Dolby Vision
    Hdr10,       ///< HDR10
    Hdr10plus,   ///< HDR10+
    Hlg,         ///< Hybrid Log-Gamma
    None,        ///< No display connected over HDMI (OTT or STB only)
    Sdr,         ///< Standard dynamic range
};

/**
 * @brief State of output protection on the video output
 */
enum class HdcpState
{
    Direct, ///< What a TV device reports
    Hdcp14, ///< HDCP 1.4 negotiated
    Hdcp22, ///< HDCP 2.2 negotiated
    None,   ///< No encrypted connection with an attached TV
};

/**
 * @brief Colorimetry of the video signal
 */
enum class OutputColorimetry
{
    Bt2020rgb, ///< BT.2020 RGB
    Bt2020ycc, ///< BT.2020 YCbCr
    Bt709,     ///< BT.709
    None,      ///< No display connected over HDMI (OTT or STB only)
    Oprgb,     ///< opRGB
};

/**
 * @brief Quantization range of the video signal
 */
enum class QuantizationRangeValue
{
    Full,    ///< Full range
    Limited, ///< Limited range
    None,    ///< No display connected over HDMI (OTT or STB only)
};

/**
 * @brief Refresh rate of the video signal
 */
enum class RefreshRateValue
{
    R0,     ///< No TV attached (OTT or STB)
    R23976, ///< 23.976 Hz
    R24,    ///< 24 Hz
    R25,    ///< 25 Hz
    R2997,  ///< 29.97 Hz
    R30,    ///< 30 Hz
    R50,    ///< 50 Hz
    R5994,  ///< 59.94 Hz
    R60,    ///< 60 Hz
};

/**
 * @brief Size of the video signal: 720x480, 720x576, 1280x720, 1920x1080 or 3840x2160; 0 x 0 if the platform has none
 */
struct VideoOutputResolution
{
    uint32_t height; ///< Height in pixels
    uint32_t width;  ///< Width in pixels
};

class IVideoOutput
{
public:
    virtual ~IVideoOutput() = default;

    /**
     * @brief Returns whether the output of an OTT or STB device is actively being displayed on the TV, from HDMI CEC
     *
     * @retval The CEC state or error. A TV device returns the Wrong device class error (-50120)
     */
    [[nodiscard]] virtual Result<CecStateValue> cecState() const = 0;

    /**
     * @brief Subscribe to CEC state changes
     *
     * @param notification : The callback function, which will be called with the new value
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnCecStateChanged(std::function<void(const CecStateValue&)>&& notification) = 0;

    /**
     * @brief Returns the color depth of the video signal on the video output, in bits
     *
     * @retval The color depth or error. A TV device never reports D0
     */
    [[nodiscard]] virtual Result<ColorDepthValue> colorDepth() const = 0;

    /**
     * @brief Returns the color format of the video signal on the active video output port or integrated display
     *
     * @retval The color format or error. A TV device never reports None
     */
    [[nodiscard]] virtual Result<ColorFormatValue> colorFormat() const = 0;

    /**
     * @brief Returns the colorimetry of the video signal on the active video output port or integrated display
     *
     * @retval The colorimetry or error. A TV device never reports None
     */
    [[nodiscard]] virtual Result<OutputColorimetry> colorimetry() const = 0;

    /**
     * @brief Returns the dynamic range format of the video signal on the video output
     *
     * @retval The dynamic range or error. A TV device never reports None
     */
    [[nodiscard]] virtual Result<DynamicRangeValue> dynamicRange() const = 0;

    /**
     * @brief Returns the current state of output protection on the video output
     *
     * @retval The HDCP state or error
     */
    [[nodiscard]] virtual Result<HdcpState> hdcp() const = 0;

    /**
     * @brief Subscribe to HDCP state changes
     *
     * @param notification : The callback function, which will be called with the new value
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnHdcpChanged(std::function<void(const HdcpState&)>&& notification) = 0;

    /**
     * @brief Returns the quantization range used on the video output
     *
     * @retval The quantization range or error. A TV device never reports None
     */
    [[nodiscard]] virtual Result<QuantizationRangeValue> quantizationRange() const = 0;

    /**
     * @brief Returns the refresh rate of the video signal on the video output, in Hz. A TV device reports the
     *        compositor refresh rate used for its integrated display
     *
     * @retval The refresh rate or error
     */
    [[nodiscard]] virtual Result<RefreshRateValue> refreshRate() const = 0;

    /**
     * @brief Subscribe to refresh rate changes
     *
     * @param notification : The callback function, which will be called with the new value
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnRefreshRateChanged(std::function<void(const RefreshRateValue&)>&& notification) = 0;

    /**
     * @brief Returns the resolution of the video signal on the video output, in pixels. A streaming app typically uses
     *        it to choose the highest video resolution worth playing. An OTT or STB device reports the resolution
     *        over HDMI, a TV device that of its panel
     *
     * @retval The resolution or error
     */
    [[nodiscard]] virtual Result<VideoOutputResolution> resolution() const = 0;

    /**
     * @brief Subscribe to video output resolution changes
     *
     * @param notification : The callback function, which will be called with the new value
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnResolutionChanged(std::function<void(const VideoOutputResolution&)>&& notification) = 0;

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

}; // class IVideoOutput

} // namespace Firebolt::VideoOutput

#endif // FIREBOLT_VIDEOOUTPUT_H
