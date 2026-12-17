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

#include "json_types/common.h"
#include <cstdint>
#include <firebolt/json_types.h>
#include <nlohmann/json.hpp>
#include <stdexcept>

namespace Firebolt::Audio::JsonData
{

// Types

// Firebolt 9 Audio.volume and Audio.onVolumeChanged: an unsigned integer from 0 to 100 inclusive
class VolumeJson : public Firebolt::JSON::NL_Json_Basic<uint32_t>
{
public:
    static constexpr uint32_t maxVolume = 100;

    void fromJson(const nlohmann::json& json) override
    {
        const uint32_t volume = ::Firebolt::JsonData::parseUnsigned(json);
        if (volume > maxVolume)
        {
            throw std::invalid_argument("Volume above 100");
        }
        value_ = volume;
    }
    [[nodiscard]] uint32_t value() const override { return value_; }

private:
    uint32_t value_{0};
};

} // namespace Firebolt::Audio::JsonData
