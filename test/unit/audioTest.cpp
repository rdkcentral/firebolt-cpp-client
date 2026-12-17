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
#include "fake_subscriptions.h"
#include "json_engine.h"
#include "mock_helper.h"

class AudioUTest : public ::testing::Test, protected MockBase
{
protected:
    static constexpr auto wrongDeviceClass = static_cast<Firebolt::Error>(-50120);

    void mockError(const std::string& method, Firebolt::Error error)
    {
        EXPECT_CALL(mockHelper, getJson(method, _))
            .WillOnce(Invoke([error](const std::string& /*methodName*/, const nlohmann::json& /*parameters*/)
                             { return Firebolt::Result<nlohmann::json>{error}; }));
    }

    FakeSubscriptions fake_{mockHelper};
    Firebolt::Audio::AudioImpl audioImpl_{mockHelper};
};

TEST_F(AudioUTest, Volume)
{
    mock("Audio.volume");
    auto expectedValue = jsonEngine.get_value("Audio.volume");

    auto result = audioImpl_.volume();
    ASSERT_TRUE(result) << "AudioImpl::volume() returned an error";
    EXPECT_EQ(*result, expectedValue.get<uint32_t>());
}

TEST_F(AudioUTest, VolumeBounds)
{
    for (const uint32_t value : {0U, 100U})
    {
        mock_with_response("Audio.volume", value);
        auto result = audioImpl_.volume();
        ASSERT_TRUE(result);
        EXPECT_EQ(*result, value);
    }
}

TEST_F(AudioUTest, VolumeAbove100IsRejected)
{
    for (const uint32_t value : {101U, 1000U, 4294967295U})
    {
        SCOPED_TRACE(value);
        mock_with_response("Audio.volume", value);
        auto result = audioImpl_.volume();
        ASSERT_FALSE(result);
        EXPECT_EQ(result.error(), Firebolt::Error::InvalidParams);
    }
}

TEST_F(AudioUTest, VolumeRejectsInvalidNumbers)
{
    const std::vector<nlohmann::json> bad = {nlohmann::json(-1),   nlohmann::json(4294967296LL),
                                             nlohmann::json(75.5), nlohmann::json(true),
                                             nlohmann::json("75"), nlohmann::json("invalid_response")};
    for (const auto& response : bad)
    {
        SCOPED_TRACE(response.dump());
        mock_with_response("Audio.volume", response);
        auto result = audioImpl_.volume();
        ASSERT_FALSE(result);
        EXPECT_EQ(result.error(), Firebolt::Error::InvalidParams);
    }
}

TEST_F(AudioUTest, VolumePassesThroughWrongDeviceClass)
{
    mockError("Audio.volume", wrongDeviceClass);
    auto result = audioImpl_.volume();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), wrongDeviceClass);
}

TEST_F(AudioUTest, Mute)
{
    mock("Audio.mute");
    auto expectedValue = jsonEngine.get_value("Audio.mute");

    auto result = audioImpl_.mute();
    ASSERT_TRUE(result) << "AudioImpl::mute() returned an error";
    EXPECT_EQ(*result, expectedValue.get<bool>());
}

TEST_F(AudioUTest, MuteFalse)
{
    mock_with_response("Audio.mute", false);
    auto result = audioImpl_.mute();
    ASSERT_TRUE(result);
    EXPECT_FALSE(*result);
}

TEST_F(AudioUTest, MuteBadResponse)
{
    mock_with_response("Audio.mute", "invalid_response");
    auto result = audioImpl_.mute();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), Firebolt::Error::InvalidParams);
}

TEST_F(AudioUTest, MutePassesThroughWrongDeviceClass)
{
    mockError("Audio.mute", wrongDeviceClass);
    auto result = audioImpl_.mute();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), wrongDeviceClass);
}

TEST_F(AudioUTest, SubscribeOnVolumeChanged)
{
    std::vector<uint32_t> received;
    auto id = audioImpl_.subscribeOnVolumeChanged([&](uint32_t value) { received.push_back(value); });
    ASSERT_TRUE(id) << "AudioImpl::subscribeOnVolumeChanged() returned an error";

    fake_.emit("Audio.onVolumeChanged", 75);
    fake_.emit("Audio.onVolumeChanged", 0);
    EXPECT_EQ(received, (std::vector<uint32_t>{75, 0}));

    ASSERT_TRUE(audioImpl_.unsubscribe(*id));
    fake_.emit("Audio.onVolumeChanged", 10);
    EXPECT_EQ(received.size(), 2U);
}

TEST_F(AudioUTest, OnVolumeChangedAbove100IsDropped)
{
    std::vector<uint32_t> received;
    auto id = audioImpl_.subscribeOnVolumeChanged([&](uint32_t value) { received.push_back(value); });
    ASSERT_TRUE(id) << "AudioImpl::subscribeOnVolumeChanged() returned an error";

    fake_.emit("Audio.onVolumeChanged", 101);
    EXPECT_TRUE(received.empty());
    EXPECT_EQ(fake_.count(), 1U) << "subscription must stay active";

    fake_.emit("Audio.onVolumeChanged", 100);
    EXPECT_EQ(received, (std::vector<uint32_t>{100}));
}

TEST_F(AudioUTest, SubscribeOnMuteChanged)
{
    std::vector<bool> received;
    auto id = audioImpl_.subscribeOnMuteChanged([&](bool value) { received.push_back(value); });
    ASSERT_TRUE(id) << "AudioImpl::subscribeOnMuteChanged() returned an error";

    fake_.emit("Audio.onMuteChanged", true);
    fake_.emit("Audio.onMuteChanged", false);
    EXPECT_EQ(received, (std::vector<bool>{true, false}));

    ASSERT_TRUE(audioImpl_.unsubscribe(*id));
    fake_.emit("Audio.onMuteChanged", true);
    EXPECT_EQ(received.size(), 2U);
}

TEST_F(AudioUTest, SubscribePassesThroughWrongDeviceClass)
{
    EXPECT_CALL(mockHelper, subscribe(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Invoke([](void*, const std::string&, std::any&&, void (*)(void*, const nlohmann::json&))
                               { return Firebolt::Result<Firebolt::SubscriptionId>{wrongDeviceClass}; }));

    auto volume = audioImpl_.subscribeOnVolumeChanged([](uint32_t) {});
    ASSERT_FALSE(volume);
    EXPECT_EQ(volume.error(), wrongDeviceClass);

    auto mute = audioImpl_.subscribeOnMuteChanged([](bool) {});
    ASSERT_FALSE(mute);
    EXPECT_EQ(mute.error(), wrongDeviceClass);
}

TEST_F(AudioUTest, UnsubscribeAllRemovesBothSubscriptions)
{
    ASSERT_TRUE(audioImpl_.subscribeOnVolumeChanged([](uint32_t) {}));
    ASSERT_TRUE(audioImpl_.subscribeOnMuteChanged([](bool) {}));
    EXPECT_EQ(fake_.count(), 2U);

    audioImpl_.unsubscribeAll();
    EXPECT_EQ(fake_.count(), 0U);
}
