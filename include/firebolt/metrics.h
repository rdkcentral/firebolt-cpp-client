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

#include "firebolt/common_types.h"
#include <firebolt/types.h>
#include <map>
#include <string>

namespace Firebolt::Metrics
{

/**
 * @brief The kind of error that occurred in the app
 */
enum class ErrorType
{
    Network,     ///< Network-related error
    Media,       ///< Media playback error
    Restriction, ///< Content restriction error
    Entitlement, ///< Content entitlement or authorization error
    Other        ///< Any other error
};

class IMetrics
{
public:
    virtual ~IMetrics() = default;

    /**
     * @brief Informs the platform that the app is minimally usable
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> ready() const = 0;

    /**
     * @brief Logs a sign in event
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> signIn() const = 0;

    /**
     * @brief Logs a sign out event
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> signOut() const = 0;

    /**
     * @brief Informs the platform that your user has started content
     *
     * @param[in] entityId  : The ID of the content entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> startContent(const std::optional<std::string>& entityId,
                                                    std::optional<Firebolt::AgePolicy> agePolicy) const = 0;

    /**
     * @brief Informs the platform that your user has stopped content
     *
     * @param[in] entityId  : The ID of the content entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> stopContent(const std::optional<std::string>& entityId,
                                                   std::optional<Firebolt::AgePolicy> agePolicy) const = 0;

    /**
     * @brief Informs the platform that your user has navigated to a page or view
     *
     * @param[in] pageId    : The ID of the page or view
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> page(const std::string& pageId,
                                            const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Informs the platform of an error that has occurred in your app
     *
     * @param[in] type        : The type of error; a value that is not one of ErrorType returns InvalidParams
     * @param[in] code        : An app-specific error code
     * @param[in] description : The error description
     * @param[in] visible     : Whether the error is visible to the user
     * @param[in] parameters  : Additional parameters for the error as key-value pairs
     * @param[in] agePolicy   : The age policy to associate with the metrics event, the age policy describes the age
     *                          group to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> error(ErrorType type, const std::string& code, const std::string& description,
                                             bool visible,
                                             const std::optional<std::map<std::string, std::string>>& parameters,
                                             const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when setting the URL of a media asset to play, in order to infer load time
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaLoadStart(const std::string& entityId,
                                                      const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when media playback actually starts due to autoplay, user-initiated play, unpausing, or recovering
     *        from a buffering interruption
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaPlaying(const std::string& entityId,
                                                    const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when media playback should start due to autoplay, user-initiated play, or unpausing
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaPlay(const std::string& entityId,
                                                 const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when media playback will pause due to an intentional pause operation
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaPause(const std::string& entityId,
                                                  const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when media playback will halt due to a network, buffer, or other unintentional constraint
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaWaiting(const std::string& entityId,
                                                    const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when a seek is initiated during media playback
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] target    : Target destination of the seek; must be a finite number
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaSeeking(const std::string& entityId, double target,
                                                    const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when a seek is completed during media playback
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] position  : Resulting position of the seek operation; must be a finite number
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaSeeked(const std::string& entityId, double position,
                                                   const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when the playback rate of media is changed
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] rate      : The new playback rate; must be a finite number
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaRateChanged(const std::string& entityId, double rate,
                                                        const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when the rendition of media is changed, such as bitrate, dimensions, or profile
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] bitrate   : The new bitrate in kbps
     * @param[in] width     : The new resolution width in pixels
     * @param[in] height    : The new resolution height in pixels
     * @param[in] profile   : A description of the new profile, e.g. 'HDR' etc.
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void>
    mediaRenditionChanged(const std::string& entityId, unsigned bitrate, unsigned width, unsigned height,
                          const std::optional<std::string>& profile,
                          const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called when playback has stopped because the end of the media was reached
     *
     * @param[in] entityId  : The ID of the media entity
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> mediaEnded(const std::string& entityId,
                                                  const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Called to inform the platform of 1st party distributor metrics
     *
     * @param[in] schema    : The schema URI of the metric type; must be a URI (scheme:rest)
     * @param[in] data      : A JSON document, as text
     * @param[in] agePolicy : The age policy to associate with the metrics event, the age policy describes the age group
     *                        to which content is directed
     *
     * @retval An ok Result on success, InvalidParams if schema is not a URI or data is not valid JSON, or an error; no
     * value is returned
     */
    [[nodiscard]] virtual Result<void> event(const std::string& schema, const std::string& data,
                                             const std::optional<Firebolt::AgePolicy>& agePolicy) const = 0;

    /**
     * @brief Inform the platform about an app's build info
     *
     * @param[in] build : The build / version of this app
     *
     * @retval An ok Result on success, or an error; no value is returned
     */
    [[nodiscard]] virtual Result<void> appInfo(const std::string& build) const = 0;
};

} // namespace Firebolt::Metrics
