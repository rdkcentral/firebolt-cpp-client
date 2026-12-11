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

namespace Firebolt::Stats
{
/**
 * @brief Memory usage of the container, in bytes
 */
struct MemoryInfo
{
    uint64_t userMemoryUsed;  ///< User memory currently used
    uint64_t userMemoryLimit; ///< Maximum user memory available
    uint64_t gpuMemoryUsed;   ///< GPU memory currently used
    uint64_t gpuMemoryLimit;  ///< Maximum GPU memory available
};

class IStats
{
public:
    virtual ~IStats() = default;

    /**
     * @brief Returns information about container memory usage in bytes.
     *
     * The values are 64-bit, unlike the 32-bit `unsigned` of Firebolt 9, because a byte count can exceed 4 GiB.
     *
     * @retval MemoryInfo struct or error
     */
    [[nodiscard]] virtual Result<MemoryInfo> memoryUsage() const = 0;
};

} // namespace Firebolt::Stats
