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

#include "audio_impl.h"
#include "json_types/common.h"
#include <firebolt/json_types.h>

namespace Firebolt::Audio
{
AudioImpl::AudioImpl(Firebolt::Helpers::IHelper& helper)
    : helper_(helper),
      subscriptionManager_(helper, this)
{
}

Result<uint32_t> AudioImpl::volume() const
{
    return helper_.get<Firebolt::JsonData::StrictUnsigned, uint32_t>("Audio.volume");
}

Result<bool> AudioImpl::mute() const
{
    return helper_.get<Firebolt::JSON::Boolean, bool>("Audio.mute");
}

Result<SubscriptionId> AudioImpl::subscribeOnVolumeChanged(std::function<void(uint32_t)>&& notification)
{
    return subscriptionManager_.subscribe<Firebolt::JsonData::StrictUnsigned, uint32_t>("Audio.onVolumeChanged",
                                                                                        std::move(notification));
}

Result<SubscriptionId> AudioImpl::subscribeOnMuteChanged(std::function<void(bool)>&& notification)
{
    return subscriptionManager_.subscribe<Firebolt::JSON::Boolean, bool>("Audio.onMuteChanged", std::move(notification));
}

Result<void> AudioImpl::unsubscribe(SubscriptionId id)
{
    return subscriptionManager_.unsubscribe(id);
}

void AudioImpl::unsubscribeAll()
{
    subscriptionManager_.unsubscribeAll();
}
} // namespace Firebolt::Audio
