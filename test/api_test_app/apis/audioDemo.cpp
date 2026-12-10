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

#include "audioDemo.h"
#include <firebolt/firebolt.h>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

using namespace Firebolt;

AudioDemo::AudioDemo()
    : DemoBase("Audio")
{
    methods_.push_back("Audio.volume");
    methods_.push_back("Audio.mute");
    methods_.push_back("Audio.onVolumeChanged");
    methods_.push_back("Audio.onMuteChanged");
}

void AudioDemo::runOption(const std::string& method)
{
    std::cout << "Running Audio method: " << method << std::endl;

    if (method == "Audio.volume")
    {
        auto r = Firebolt::IFireboltAccessor::Instance().AudioInterface().volume();
        if (succeed(r))
        {
            std::cout << "Audio volume: " << *r << std::endl;
        }
    }
    else if (method == "Audio.mute")
    {
        auto r = Firebolt::IFireboltAccessor::Instance().AudioInterface().mute();
        if (succeed(r))
        {
            std::cout << "Audio mute: " << std::boolalpha << *r << std::endl;
        }
    }
    else if (method == "Audio.onVolumeChanged")
    {
        auto r = Firebolt::IFireboltAccessor::Instance().AudioInterface().subscribeOnVolumeChanged(
            [](uint32_t volume) { std::cout << "Audio volume changed: " << volume << std::endl; });
        if (succeed(r))
        {
            std::cout << "Subscribed to Audio.onVolumeChanged with SubscriptionId: " << *r << std::endl;
        }
    }
    else if (method == "Audio.onMuteChanged")
    {
        auto r = Firebolt::IFireboltAccessor::Instance().AudioInterface().subscribeOnMuteChanged(
            [](bool mute) { std::cout << "Audio mute changed: " << std::boolalpha << mute << std::endl; });
        if (succeed(r))
        {
            std::cout << "Subscribed to Audio.onMuteChanged with SubscriptionId: " << *r << std::endl;
        }
    }
}
