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

#include "firebolt/firebolt.h"
#include "json_engine.h"
#include "utils.h"
#include <gtest/gtest.h>
#include <iostream>

class AudioCTest : public ::testing::Test
{
protected:
    void SetUp() override { eventReceived = false; }

    std::condition_variable cv;
    std::mutex mtx;
    bool eventReceived;

    JsonEngine jsonEngine;
};

TEST_F(AudioCTest, Volume)
{
    auto expectedValue = jsonEngine.get_value("Audio.volume");
    auto result = Firebolt::IFireboltAccessor::Instance().AudioInterface().volume();
    ASSERT_TRUE(result) << "AudioImpl::volume() returned an error";
    EXPECT_EQ(*result, expectedValue.get<uint32_t>());
}

TEST_F(AudioCTest, Mute)
{
    auto expectedValue = jsonEngine.get_value("Audio.mute");
    auto result = Firebolt::IFireboltAccessor::Instance().AudioInterface().mute();
    ASSERT_TRUE(result) << "AudioImpl::mute() returned an error";
    EXPECT_EQ(*result, expectedValue.get<bool>());
}

TEST_F(AudioCTest, SubscribeOnVolumeChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().AudioInterface().subscribeOnVolumeChanged(
        [&](uint32_t value)
        {
            std::cout << "[Subscription] Audio volume changed" << '\n';
            EXPECT_EQ(value, 75U);
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    ASSERT_TRUE(id) << toError(id);
    verifyEventSubscription(id);
    triggerEvent("Audio.onVolumeChanged", R"({ "value": 75 })");

    verifyEventReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().AudioInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}

TEST_F(AudioCTest, SubscribeOnVolumeChangedDropsVolumeAbove100)
{
    uint32_t lastVolume = 0;
    auto id = Firebolt::IFireboltAccessor::Instance().AudioInterface().subscribeOnVolumeChanged(
        [&](uint32_t value)
        {
            {
                std::lock_guard<std::mutex> lock(mtx);
                lastVolume = value;
                eventReceived = true;
            }
            cv.notify_one();
        });

    ASSERT_TRUE(id) << toError(id);
    verifyEventSubscription(id);

    // The mock refuses to send an out-of-range event, so send it raw to reach the client.
    triggerRaw(R"({ "method": "Audio.onVolumeChanged", "params": { "value": 101 } })");
    verifyEventNotReceived(mtx, cv, eventReceived);

    triggerEvent("Audio.onVolumeChanged", R"({ "value": 100 })");
    verifyEventReceived(mtx, cv, eventReceived);
    EXPECT_EQ(lastVolume, 100U);

    auto result = Firebolt::IFireboltAccessor::Instance().AudioInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}

TEST_F(AudioCTest, SubscribeOnMuteChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().AudioInterface().subscribeOnMuteChanged(
        [&](bool value)
        {
            std::cout << "[Subscription] Audio mute changed" << '\n';
            EXPECT_EQ(value, true);
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    ASSERT_TRUE(id) << toError(id);
    verifyEventSubscription(id);
    triggerEvent("Audio.onMuteChanged", R"({ "value": true })");

    verifyEventReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().AudioInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}
