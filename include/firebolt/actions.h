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

#ifndef FIREBOLT_ACTIONS_H
#define FIREBOLT_ACTIONS_H

#include <firebolt/types.h>
#include <functional>
#include <optional>
#include <string>
#include <utility>

namespace Firebolt::Actions
{

/**
 * @brief An intent received from the platform
 */
struct Intent
{
    std::string intent;   ///< The intent, as JSON text
    uint32_t intentId{0}; ///< Monotonic; greater than the id of the previous intent
};

class IActions
{
public:
    virtual ~IActions() = default;

    /**
     * @brief Returns the intent most recently received from the platform. Typically called by an app after it becomes
     *        active
     *
     * @retval The intent or error
     */
    [[nodiscard]] virtual Result<Intent> intent() const = 0;

    /**
     * @brief Subscribe to intents sent by the platform
     *
     * @param notification : The callback function, which will be called with each new intent
     *
     * @retval SubscriptionId or error
     */
    virtual Result<SubscriptionId> subscribeOnIntent(std::function<void(const Intent&)>&& notification) = 0;

    /**
     * @brief Same as subscribeOnIntent()
     */
    virtual Result<SubscriptionId> subscribeOnIntentChanged(std::function<void(const Intent&)>&& notification)
    {
        return subscribeOnIntent(std::move(notification));
    }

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
     * @brief Sends an intent to the platform
     *
     * @param[in] intent       : The intent to send, a JSON document as text
     * @param[in] handlerAppId : ID of the application that should handle the intent
     *
     * @retval An ok Result on success, InvalidParams if intent is not valid JSON, or an error
     */
    [[nodiscard]] virtual Result<void> start(const std::string& intent,
                                             std::optional<std::string> handlerAppId = std::nullopt) const = 0;

}; // class IActions

} // namespace Firebolt::Actions

#endif // FIREBOLT_ACTIONS_H
