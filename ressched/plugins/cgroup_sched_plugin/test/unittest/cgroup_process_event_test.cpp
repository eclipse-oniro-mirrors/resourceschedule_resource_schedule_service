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

#include <dlfcn.h>
#include <gtest/gtest.h>
#include <iostream>
#include <memory>
#include "cgroup_sched_test.h"
#include "res_type.h"
#include "cgroup_event_handler.h"
#include "sched_controller.h"
#include "sched_policy.h"
#include "supervisor.h"
#include "ability_info.h"
#include "background_mode.h"
#include "appmgr/app_mgr_constants.h"

using namespace testing::ext;
using namespace OHOS::ResourceSchedule::CgroupSetting;

namespace OHOS {
namespace ResourceSchedule {
namespace CgroupSetting {
/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_041
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_041, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_SCENE_SCHED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_042
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_042, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WEB_GESTURE_MOVE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_043
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_043, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WEB_SLIDE_NORMAL;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_044
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_044, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_LOAD_URL;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_045
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_045, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_MOUSEWHEEL;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_046
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_046, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_047
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_047, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_MMI_INPUT_STATE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_048
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_048, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_ANCO_CUST;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_050
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_050, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_TIMEZONE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_051
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_051, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_CONNECTION_OBSERVER;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_052
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_052, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_AV_SESSION_ON_SESSION_CREATE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_053
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_053, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_AV_SESSION_ON_SESSION_RELEASE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_054
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_054, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_AV_SESSION_ON_TOP_SESSION_CHANGE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_055
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_055, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_ON_APP_STATE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_056
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_056, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_EFFICIENCY_RESOURCES_STATE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_057
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_057, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_AV_CODEC_STATE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_058
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_058, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_NITZ_TIME_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_059
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_059, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_TIME_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_060
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_060, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_NITZ_TIMEZONE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_061
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_061, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_CHARGING_DISCHARGING;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_062
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_062, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_USB_DEVICE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_063
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_063, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_CALL_STATE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_064
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_064, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WIFI_P2P_STATE_CHANGED;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_065
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_065, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_APP_ASSOCIATED_START;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_066
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_066, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_THERMAL_STATE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_067
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_067, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SOCPERF_CUST_EVENT_BEGIN;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_068
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_068, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SOCPERF_CUST_EVENT_END;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_069
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_069, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WINDOW_DRAWING_CONTENT_CHANGE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_070
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_070, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_SCREEN_CAPTURE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_071
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_071, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_LONG_FRAME;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_072
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_072, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_KEY_PERF_SCENE;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_073
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_073, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SUPER_LAUNCHER;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_074
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_074, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_CAST_SCREEN;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_075
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_075, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPR_SCREEN_COLLABROATION;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_076
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_076, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SA_CONTROL_APP_EVENT;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_077
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_077, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SYSTEM_CPU_LOAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_078
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_078, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_UPLOAD_DOWNLOAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_079
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_079, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_SPLIT_SCREEN;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_80
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_080, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_FLOATING_WINDOW;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_081
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_081, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WINDOW_FOCUS;
    int64_t value = ResType::WindowFocusStatus::WINDOW_FOCUS;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["windowId"] = std::to_string(100);
    payload["windowType"] = std::to_string(200);
    payload["displayId"] = 0;
    cgroupEventHandler->HandleFocusStateChange(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_082
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_082, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_WINDOW_FOCUS;
    int64_t value = ResType::WindowFocusStatus::WINDOW_UNFOCUS;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["windowId"] = std::to_string(100);
    payload["windowType"] = std::to_string(200);
    payload["displayId"] = 0;
    cgroupEventHandler->HandleFocusStateChange(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_083
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_083, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_PROCESS_STATE_CHANGE;
    int64_t value = ResType::ProcessStatus::PROCESS_CREATED;
    nlohmann::json payload;
    cgroupEventHandler->HandleProcessStateChangedEx(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);

    value = ResType::ProcessStatus::PROCESS_DIED;
    cgroupEventHandler->HandleProcessStateChangedEx(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);

    value = ResType::ProcessStatus::PROCESS_BACKGROUND;
    cgroupEventHandler->HandleProcessStateChangedEx(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_085
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_085, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    cgroupEventHandler->ProcessEvent(1, 1235);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_086
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_086, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->HandleAbilityAdded(501, "test");
    cgroupEventHandler->SetSupervisor(supervisor_);
    cgroupEventHandler->HandleAbilityAdded(501, "test");
    cgroupEventHandler->HandleAbilityAdded(3301, "test");
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_087
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_087, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = ResType::TRANSIENT_TASK_START;
    nlohmann::json payload;
    cgroupEventHandler->HandleTransientTaskStatus(resType, value, payload);
    payload["uid"] = std::to_string(0);
    cgroupEventHandler->HandleTransientTaskStatus(resType, value, payload);
    payload["pid"] = std::to_string(1234);
    cgroupEventHandler->HandleTransientTaskStatus(resType, value, payload);
    payload["bundleName"] = "com.ohos.test";
    cgroupEventHandler->HandleTransientTaskStatus(resType, value, payload);
    value = ResType::TRANSIENT_TASK_END;
    cgroupEventHandler->HandleTransientTaskStatus(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_088
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_088, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = ResType::CONTINUOUS_TASK_START;
    nlohmann::json payload;
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    payload["uid"] = std::to_string(0);
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    payload["pid"] = std::to_string(1234);
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    payload["abilityId"] = std::to_string(12);;
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);

    value = ResType::CONTINUOUS_TASK_UPDATE;
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    payload["typeIds"] = 1;
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    payload["typeIds"] = {1, 2, 3};
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);

    value = ResType::CONTINUOUS_TASK_END;
    cgroupEventHandler->HandleContinuousTaskStatus(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_089
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_089, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_EXTENSION_STATE_CHANGE;
    int64_t value = 0;
    nlohmann::json payload;
    cgroupEventHandler->HandleUIExtensionAbilityStateChange(resType, value, payload);

    payload["extensionAbilityType"] = std::to_string(0);
    cgroupEventHandler->HandleUIExtensionAbilityStateChange(resType, value, payload);

    payload["uiExtensionState"] = std::to_string(2);
    cgroupEventHandler->HandleUIExtensionAbilityStateChange(resType, value, payload);

    payload["extensionAbilityType"] = std::to_string(500);
    cgroupEventHandler->HandleUIExtensionAbilityStateChange(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_090
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_090, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    std::shared_ptr<ProcessRecord> proc = nullptr;
    std::shared_ptr<Application> app = nullptr;
    int32_t state = 1;
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 200, proc, app);

    cgroupEventHandler->SetSupervisor(supervisor_);
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 200, proc, app);
    state = 0;
    app = supervisor_->GetAppRecordNonNull(1000);
    proc = app->GetProcessRecordNonNull(2000);
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 200, proc, app);
    std::shared_ptr<ProcessRecord> hostProc = app->GetProcessRecordNonNull(3000);
    proc->hostPid_ = 3000;
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 200, proc, app);
    hostProc->GetWindowInfoNonNull(200);
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 200, proc, app);
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 300, proc, app);
    std::shared_ptr<ProcessRecord> procOther = app->GetProcessRecordNonNull(3000);
    procOther->GetWindowInfoNonNull(300);
    cgroupEventHandler->UpdateActivepWebRenderInfo(state, 300, proc, app);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_091
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_091, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = 0;
    nlohmann::json payload;
    payload["UID"] = "1000";
    payload["PID"] = "1000";
    cgroupEventHandler->HandleNapModeEvent(resType, value, payload);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleNapModeEvent(resType, value, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_092
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_092, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(nullptr);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ == nullptr);
    uint32_t resType = 0;
    int64_t value = 0;
    nlohmann::json payload;
    cgroupEventHandler->HandleNapModeEvent(resType, value, payload);
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    payload["uid"] = "0";
    payload["pid"] = "0";
    cgroupEventHandler->HandleNapModeEvent(resType, value, payload);
    payload["UID"] = "0";
    payload["PID"] = "0";
    cgroupEventHandler->HandleNapModeEvent(resType, value, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_GamePrelaunch_002
 * @tc.desc: Test HandlePrelaunch with GAME_PRELAUNCH mode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_GamePrelaunch_002, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");

    // Test with GAME_PRELAUNCH and ABILITY_STATE_CREATE
    // HandlePrelaunch only handles PRE_LAUNCH, not GAME_PRELAUNCH
    bool result = cgroupEventHandler->HandlePrelaunch(
        (int32_t)AppExecFwk::AbilityState::ABILITY_STATE_CREATE,
        (int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    EXPECT_FALSE(result);

    // Test with GAME_PRELAUNCH and ABILITY_STATE_BACKGROUND
    result = cgroupEventHandler->HandlePrelaunch(
        (int32_t)AppExecFwk::AbilityState::ABILITY_STATE_BACKGROUND,
        (int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    EXPECT_FALSE(result);

    // Test with GAME_PRELAUNCH and other states
    result = cgroupEventHandler->HandlePrelaunch(
        (int32_t)AppExecFwk::AbilityState::ABILITY_STATE_FOREGROUND,
        (int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_GamePrelaunch_003
 * @tc.desc: Test HandleProcessStateChanged with GAME_PRELAUNCH mode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_GamePrelaunch_003, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);

    // Create process first
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.game.test";
    payload["hostPid"] = std::to_string(0);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string((int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);

    // Test process state change with GAME_PRELAUNCH and BACKGROUND
    payload["state"] = std::to_string((int32_t)ResType::ProcessStatus::PROCESS_BACKGROUND);
    cgroupEventHandler->HandleProcessStateChanged(resType, value, payload);

    auto procRecord = supervisor_->GetAppRecord(1000)->GetProcessRecord(1234);
    EXPECT_TRUE(procRecord != nullptr);
    EXPECT_TRUE(procRecord->setSchedGroup_ != SP_BACKGROUND);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_GamePrelaunch_005
 * @tc.desc: Test HandleAbilityStateChanged with GAME_PRELAUNCH mode
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_GamePrelaunch_005, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);

    // Create process first
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.game.test";
    payload["abilityName"] = "GameAbility";
    payload["recordId"] = std::to_string(1);
    payload["hostPid"] = std::to_string(0);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string((int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);

    // Test ability state change with GAME_PRELAUNCH and ABILITY_STATE_CREATE
    payload["abilityState"] = std::to_string((int32_t)AppExecFwk::AbilityState::ABILITY_STATE_CREATE);
    payload["abilityType"] = std::to_string((int32_t)AppExecFwk::AbilityType::PAGE);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);

    // Verify that no cgroup adjustment happened (should be ignored)
    auto procRecord = supervisor_->GetAppRecord(1000)->GetProcessRecord(1234);
    EXPECT_TRUE(procRecord != nullptr);
    EXPECT_TRUE(procRecord->setSchedGroup_ != SP_FOREGROUND);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_GamePrelaunch_006
 * @tc.desc: Test HandleProcessStateChanged with GAME_PRELAUNCH mode and FOREGROUND state
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_GamePrelaunch_006, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);

    // Create process first
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.game.test";
    payload["hostPid"] = std::to_string(0);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string((int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);

    // Test process state change with GAME_PRELAUNCH and FOREGROUND
    payload["state"] = std::to_string((int32_t)ResType::ProcessStatus::PROCESS_FOREGROUND);
    cgroupEventHandler->HandleProcessStateChanged(resType, value, payload);

    // Verify that no cgroup adjustment happened (should be ignored)
    auto procRecord = supervisor_->GetAppRecord(1000)->GetProcessRecord(1234);
    EXPECT_TRUE(procRecord != nullptr);
    EXPECT_TRUE(procRecord->setSchedGroup_ != SP_FOREGROUND);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_GamePrelaunch_007
 * @tc.desc: Test HandleProcessStateChanged with GAME_PRELAUNCH mode and BACKGROUND state
 * @tc.type: FUNC
 * @tc.require:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_GamePrelaunch_007, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);

    // Create process first
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.game.test";
    payload["hostPid"] = std::to_string(0);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string((int32_t)AppExecFwk::PreloadMode::GAME_PRELAUNCH);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);

    // Test process state change with GAME_PRELAUNCH and BACKGROUND
    payload["state"] = std::to_string((int32_t)ResType::ProcessStatus::PROCESS_BACKGROUND);
    cgroupEventHandler->HandleProcessStateChanged(resType, value, payload);

    // Verify that no cgroup adjustment happened (should be ignored)
    auto procRecord = supervisor_->GetAppRecord(1000)->GetProcessRecord(1234);
    EXPECT_TRUE(procRecord != nullptr);
    EXPECT_TRUE(procRecord->setSchedGroup_ != SP_BACKGROUND);
}

} // namespace CgroupSetting
} // namespace ResourceSchedule
} // namespace OHOS
