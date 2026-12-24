/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RESSCHED_PLUGINS_CGROUP_SCHED_PLUGIN_TEST_UNITTEST_CGROUP_SCHED_TEST_H
#define RESSCHED_PLUGINS_CGROUP_SCHED_PLUGIN_TEST_UNITTEST_CGROUP_SCHED_TEST_H

#include <cstdint>
#include <gtest/gtest.h>
#include <memory>
#include "supervisor.h"

namespace OHOS {
namespace ResourceSchedule {
namespace CgroupSetting {
constexpr int32_t INVALID_EXTENSION_TYPE = -1;

class CGroupSchedTest : public testing::Test {
public:
    std::shared_ptr<Supervisor> supervisor_;
    static void SetUpTestCase(void);
    static void TearDownTestCase(void);
    void SetUp();
    void TearDown();
};
} // namespace CgroupSetting
} // namespace ResourceSchedule
} // namespace OHOS

#endif // RESSCHED_PLUGINS_CGROUP_SCHED_PLUGIN_TEST_UNITTEST_CGROUP_SCHED_TEST_H
