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
#include <condition_variable>
#include <gtest/gtest.h>
#include <mutex>

class DisplayCTest : public ::testing::Test
{
protected:
    void SetUp() override { eventReceived = false; }

    std::condition_variable cv;
    std::mutex mtx;
    bool eventReceived;

    JsonEngine jsonEngine;
};

TEST_F(DisplayCTest, Connected)
{
    auto expectedValue = jsonEngine.get_value("Display.connected");
    auto result = Firebolt::IFireboltAccessor::Instance().DisplayInterface().connected();
    ASSERT_TRUE(result) << "DisplayImpl::connected() returned an error";
    EXPECT_EQ(*result, expectedValue.get<bool>());
}

TEST_F(DisplayCTest, SubscribeOnConnectedChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().DisplayInterface().subscribeOnConnectedChanged(
        [&](bool connected)
        {
            EXPECT_FALSE(connected);
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    ASSERT_TRUE(id) << toError(id);
    verifyEventSubscription(id);

    triggerEvent("Display.onConnectedChanged", R"({ "value": false })");
    verifyEventReceived(mtx, cv, eventReceived);

    SetUp();
    triggerEvent("Display.onConnectedChanged", R"({ "value": "bad_response" })");
    verifyEventNotReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().DisplayInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}

TEST_F(DisplayCTest, Edid)
{
    auto expectedValue = jsonEngine.get_value("Display.edid");
    auto result = Firebolt::IFireboltAccessor::Instance().DisplayInterface().edid();
    ASSERT_TRUE(result) << "DisplayImpl::edid() returned an error";

    EXPECT_EQ(*result, expectedValue.get<std::string>());
}

TEST_F(DisplayCTest, MaxResolution)
{
    auto expectedValue = jsonEngine.get_value("Display.maxResolution");

    auto result = Firebolt::IFireboltAccessor::Instance().DisplayInterface().maxResolution();
    ASSERT_TRUE(result) << "DisplayImpl::maxResolution() returned an error";

    EXPECT_EQ(result->height, expectedValue.at("height").get<uint32_t>());
    EXPECT_EQ(result->width, expectedValue.at("width").get<uint32_t>());
}

TEST_F(DisplayCTest, Size)
{
    auto expectedValue = jsonEngine.get_value("Display.size");
    auto result = Firebolt::IFireboltAccessor::Instance().DisplayInterface().size();
    ASSERT_TRUE(result) << "DisplayImpl::size() returned an error";

    EXPECT_EQ(result->height, expectedValue.at("height").get<uint32_t>());
    EXPECT_EQ(result->width, expectedValue.at("width").get<uint32_t>());
}
