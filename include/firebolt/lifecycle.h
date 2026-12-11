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
#include <vector>

namespace Firebolt::Lifecycle
{

/**
 * @brief The app lifecycle state
 */
enum class LifecycleState
{
    INITIALIZING, ///< Starting up; the first state an app can observe
    ACTIVE,       ///< In the foreground and interactive
    PAUSED,       ///< In the foreground but not interactive
    SUSPENDED,    ///< In the background
    HIBERNATED,   ///< In deep background with reduced resources
    TERMINATING,  ///< Being shut down; the final state
};

/**
 * @brief The app close type
 */
enum class CloseType
{
    DEACTIVATE,      ///< Deactivate the app if active, typically a user closing it
    UNLOAD,          ///< Deactivate if active, then terminate, typically after an error
    KILL_RELOAD,     ///< Kill the app, then reload it to paused or suspended (by policy)
    KILL_REACTIVATE, ///< Kill the app, reload it, then activate it
};

/**
 * @brief Represents a transition between two lifecycle states
 */
struct StateChange
{
    LifecycleState oldState; ///< The state the app moved from
    LifecycleState newState; ///< The state the app moved to
};

class ILifecycle
{
public:
    virtual ~ILifecycle() = default;

    /**
     * @brief Request the platform to deactivate the app, and possibly take further action
     *
     * @param[in] type The type of the close the app is requesting:
     *                 DEACTIVATE - app is deactivated (if active), typically a user closing an app;
     *                 UNLOAD - app is deactivated (if active) and terminated, typically an app has detected an error;
     *                 KILL_RELOAD - app is killed, then reloaded to paused or suspended (by policy);
     *                 KILL_REACTIVATE - app is killed, reloaded, then activated.
     *                 A value that is not one of CloseType returns InvalidParams
     */
    [[nodiscard]] virtual Result<void> close(const CloseType& type) const = 0;

    /**
     * @brief Get the current lifecycle state of the app
     *
     * Apps should normally use subscribeOnStateChanged() instead.
     *
     * @retval The current lifecycle state or error
     */
    [[nodiscard]] virtual Result<LifecycleState> state() const = 0;

    /**
     * @brief Subscribe to lifecycle state changes
     *
     * The app stays in INITIALIZING until it subscribes. Valid transitions: INITIALIZING to PAUSED or SUSPENDED;
     * PAUSED to ACTIVE or SUSPENDED; ACTIVE to PAUSED; SUSPENDED to PAUSED or HIBERNATED; HIBERNATED to SUSPENDED;
     * any state to TERMINATING. If the app process was stopped (for example hibernated) and the connection stayed
     * open, a change missed meanwhile is delivered once after the process resumes. This does not happen after a
     * dropped connection.
     *
     * @param notification : The callback function, which receives a vector of state changes performed by the platform.
     *                       The platform always sends exactly one state change per notification
     *
     * @retval The subscriptionId or error
     */
    virtual Result<SubscriptionId>
    subscribeOnStateChanged(std::function<void(const std::vector<StateChange>&)>&& notification) = 0;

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
} // namespace Firebolt::Lifecycle
