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

#include "json_types/device.h"
#include "firebolt/firebolt.h"
#include "json_engine.h"
#include "utils.h"
#include <gtest/gtest.h>
#include <iostream>

class DeviceCTest : public ::testing::Test
{
protected:
    void SetUp() override { eventReceived = false; }

    std::condition_variable cv;
    std::mutex mtx;
    bool eventReceived;

    JsonEngine jsonEngine;
};

TEST_F(DeviceCTest, ChipsetId)
{
    auto expectedValue = jsonEngine.get_value("Device.chipsetId");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().chipsetId();
    ASSERT_TRUE(result) << "DeviceImpl::chipsetId() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, DeviceClass)
{
    auto expectedValue = jsonEngine.get_value("Device.deviceClass");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().deviceClass();
    ASSERT_TRUE(result) << "DeviceImpl::deviceClass() returned an error";
    EXPECT_EQ(static_cast<int>(*result), static_cast<int>(Firebolt::Device::JsonData::DeviceClassEnum.at(expectedValue)));
}
TEST_F(DeviceCTest, OsName)
{
    auto expectedValue = jsonEngine.get_value("Device.osName");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().osName();
    ASSERT_TRUE(result) << "DeviceImpl::osName() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, SetOsName)
{
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().setOsName("Linux");
    ASSERT_TRUE(result) << "DeviceImpl::setOsName() returned an error";
}

TEST_F(DeviceCTest, OsVersion)
{
    auto expectedValue = jsonEngine.get_value("Device.osVersion");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().osVersion();
    ASSERT_TRUE(result) << "DeviceImpl::osVersion() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, SetOsVersion)
{
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().setOsVersion("5.15.0");
    ASSERT_TRUE(result) << "DeviceImpl::setOsVersion() returned an error";
}

TEST_F(DeviceCTest, Firmware)
{
    auto expectedValue = jsonEngine.get_value("Device.firmware");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().firmware();
    ASSERT_TRUE(result) << "DeviceImpl::firmware() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, Hdr)
{
    auto expectedValue = jsonEngine.get_value("Device.hdr");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().hdr();
    ASSERT_TRUE(result) << "DeviceImpl::hdr() returned an error";
    EXPECT_EQ(result->hdr10, expectedValue["hdr10"].get<bool>());
    EXPECT_EQ(result->hdr10Plus, expectedValue["hdr10Plus"].get<bool>());
    EXPECT_EQ(result->dolbyVision, expectedValue["dolbyVision"].get<bool>());
    EXPECT_EQ(result->hlg, expectedValue["hlg"].get<bool>());
}

TEST_F(DeviceCTest, TimeInActiveState)
{
    auto expectedValue = jsonEngine.get_value("Device.timeInActiveState");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().timeInActiveState();
    ASSERT_TRUE(result) << "DeviceImpl::timeInActiveState() returned an error";
    if (expectedValue.empty())
    {
        std::cout << "[ !!!      ] Expected is empty, received: " << *result << '\n';
        return;
    }
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, Uid)
{
    auto expectedValue = jsonEngine.get_value("Device.uid");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().uid();
    ASSERT_TRUE(result) << "DeviceImpl::uid() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, Uptime)
{
    auto expectedValue = jsonEngine.get_value("Device.uptime");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().uptime();
    ASSERT_TRUE(result) << "DeviceImpl::uptime() returned an error";
    if (expectedValue.empty())
    {
        std::cout << "[ !!!      ] Expected is empty, received: " << *result << '\n';
        return;
    }
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, SubscribeOnHdrChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().DeviceInterface().subscribeOnHdrChanged(
        [&](const Firebolt::Device::HDRFormat& value)
        {
            std::cout << "[Subscription] Device HDR changed" << '\n';
            EXPECT_EQ(value.hdr10, true);
            EXPECT_EQ(value.hdr10Plus, true);
            EXPECT_EQ(value.dolbyVision, true);
            EXPECT_EQ(value.hlg, true);
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    verifyEventSubscription(id);

    triggerEvent("Device.onHdrChanged", R"({"hdr10": true, "hdr10Plus": true, "dolbyVision": true, "hlg": true})");
    verifyEventReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}

TEST_F(DeviceCTest, DolbyAtmosExperienceAvailable)
{
    auto expectedValue = jsonEngine.get_value("Device.dolbyAtmosExperienceAvailable");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().dolbyAtmosExperienceAvailable();
    ASSERT_TRUE(result) << "DeviceImpl::dolbyAtmosExperienceAvailable() returned an error";
    EXPECT_EQ(*result, expectedValue.get<bool>());
}

TEST_F(DeviceCTest, SubscribeOnDolbyAtmosExperienceAvailableChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().DeviceInterface().subscribeOnDolbyAtmosExperienceAvailableChanged(
        [&](const bool& value)
        {
            std::cout << "[Subscription] Device Dolby Atmos experience availability changed" << '\n';
            EXPECT_EQ(value, true);
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    verifyEventSubscription(id);

    triggerEvent("Device.onDolbyAtmosExperienceAvailableChanged", R"({ "value": true })");
    verifyEventReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}

TEST_F(DeviceCTest, Name)
{
    auto expectedValue = jsonEngine.get_value("Device.name");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().name();
    ASSERT_TRUE(result) << "DeviceImpl::name() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, BrandName)
{
    auto expectedValue = jsonEngine.get_value("Device.brandName");
    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().brandName();
    ASSERT_TRUE(result) << "DeviceImpl::brandName() returned an error";
    EXPECT_EQ(*result, expectedValue);
}

TEST_F(DeviceCTest, SubscribeOnNameChanged)
{
    auto id = Firebolt::IFireboltAccessor::Instance().DeviceInterface().subscribeOnNameChanged(
        [&](const std::string& value)
        {
            std::cout << "[Subscription] Device name changed" << '\n';
            EXPECT_EQ(value, "Living Room TV");
            {
                std::lock_guard<std::mutex> lock(mtx);
                eventReceived = true;
            }
            cv.notify_one();
        });

    verifyEventSubscription(id);

    triggerEvent("Device.onNameChanged", R"("Living Room TV")");
    verifyEventReceived(mtx, cv, eventReceived);

    auto result = Firebolt::IFireboltAccessor::Instance().DeviceInterface().unsubscribe(id.value());
    verifyUnsubscribeResult(result);
}
