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

#include "firebolt/accessibility.h"
#include "firebolt/actions.h"
#include "firebolt/advertising.h"
#include "firebolt/audio.h"
#include "firebolt/client_export.h"
#include "firebolt/device.h"
#include "firebolt/discovery.h"
#include "firebolt/display.h"
#include "firebolt/lifecycle.h"
#include "firebolt/localization.h"
#include "firebolt/metrics.h"
#include "firebolt/network.h"
#include "firebolt/presentation.h"
#include "firebolt/speechsynthesis.h"
#include "firebolt/stats.h"
#include "firebolt/texttospeech.h"
#include "firebolt/videooutput.h"
#include <firebolt/config.h>
#include <firebolt/types.h>
#include <functional>

namespace Firebolt
{
class FIREBOLTCLIENT_EXPORT IFireboltAccessor
{
public:
    virtual ~IFireboltAccessor() = default;

    /**
     * @brief Connection status listener callback
     *
     * @param connected : Connection status: true - Connected, false - Disconnected
     * @param error     : Reason, if any.
     *
     * @return None
     */
    using OnConnectionChanged = std::function<void(const bool connected, const Firebolt::Error error)>;

    /**
     * @brief Get the FireboltAccessor singleton instance
     *
     * @return FireboltAccessor Instance
     */
    static IFireboltAccessor& Instance();

    /**
     * @brief Attempt a initialize Firebolt Client and connection to the endpoint using given config.
     *        This method is asynchronous and the user is expected to wait for the OnConnectionChanged callback
     *        to report successful connection before calling APIs methods
     *
     * @note  Returns Error::General if called from an event callback.
     *
     * @note  Do not call APIs from the connection status listener: their reply cannot be read until it returns, so
     *        they fail with Error::Timedout. Signal another thread instead.
     *
     * @param config   : Configuration parameters
     * @param listener : Connection status listener
     *
     * @return Firebolt::Error
     */
    virtual Firebolt::Error Connect(const Firebolt::Config& config, OnConnectionChanged listener) = 0;

    /**
     * @brief Disconnects from the Websocket endpoint.
     *
     * Removes all subscriptions. Called from an event or connection callback, it returns Error::General, the
     * connection stays open and the subscriptions are kept.
     *
     * @return Firebolt::Error
     */
    virtual Firebolt::Error Disconnect() = 0;

    /**
     * @brief Returns instance of Accessibility interface
     *
     * @return Reference to Accessibility interface
     */
    virtual Accessibility::IAccessibility& AccessibilityInterface() = 0;

    /**
     * @brief Returns instance of Advertising interface
     *
     * @return Reference to Advertising interface
     */
    virtual Advertising::IAdvertising& AdvertisingInterface() = 0;

    /**
     * @brief Returns instance of Device interface
     *
     * @return Reference to Device interface
     */
    virtual Device::IDevice& DeviceInterface() = 0;

    /**
     * @brief Returns instance of Discovery interface
     *
     * @return Reference to Discovery interface
     */
    virtual Discovery::IDiscovery& DiscoveryInterface() = 0;

    /**
     * @brief Returns instance of Display interface
     *
     * @return Reference to Display interface
     */
    virtual Display::IDisplay& DisplayInterface() = 0;

    /**
     * @brief Returns instance of Lifecycle interface
     *
     * @return Reference to Lifecycle interface
     */
    virtual Lifecycle::ILifecycle& LifecycleInterface() = 0;

    /**
     * @brief Returns instance of Localization interface
     *
     * @return Reference to Localization interface
     */
    virtual Localization::ILocalization& LocalizationInterface() = 0;

    /**
     * @brief Returns instance of Metrics interface
     *
     * @return Reference to Metrics interface
     */
    virtual Metrics::IMetrics& MetricsInterface() = 0;

    /**
     * @brief Returns instance of Network interface
     *
     * @return Reference to Network interface
     */
    virtual Network::INetwork& NetworkInterface() = 0;

    /**
     * @brief Returns instance of Presentation interface
     *
     * @return Reference to Presentation interface
     */
    virtual Presentation::IPresentation& PresentationInterface() = 0;

    /**
     * @brief Returns instance of Stats interface
     *
     * @return Reference to Stats interface
     */
    virtual Stats::IStats& StatsInterface() = 0;

    /**
     * @brief Returns instance of TextToSpeech interface (deprecated; use SpeechSynthesisInterface)
     *
     * @return Reference to TextToSpeech interface
     */
    virtual TextToSpeech::ITextToSpeech& TextToSpeechInterface() = 0;

    /**
     * @brief Returns instance of SpeechSynthesis interface
     *
     * @return Reference to SpeechSynthesis interface
     */
    virtual SpeechSynthesis::ISpeechSynthesis& SpeechSynthesisInterface() = 0;

    /**
     * @brief Returns instance of Actions interface
     *
     * @return Reference to Actions interface
     */
    virtual Actions::IActions& ActionsInterface() = 0;

    /**
     * @brief Returns instance of VideoOutput interface
     *
     * @return Reference to VideoOutput interface
     */
    virtual VideoOutput::IVideoOutput& VideoOutputInterface() = 0;

    /**
     * @brief Returns instance of Audio interface
     *
     * @return Reference to Audio interface
     */
    virtual Audio::IAudio& AudioInterface() = 0;
};
} // namespace Firebolt
