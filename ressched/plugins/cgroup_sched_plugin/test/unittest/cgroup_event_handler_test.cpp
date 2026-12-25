/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
#include "ressched_utils.h"

using namespace testing::ext;
using namespace OHOS::ResourceSchedule::CgroupSetting;

namespace OHOS {
namespace ResourceSchedule {
namespace {
    // record of the last DeliverResourceExt forwarding behavior
    struct DeliverCallRecord {
        int32_t callCount = 0;
        uint32_t resType = 0;
        int64_t value = 0;
        nlohmann::json payload;
        nlohmann::json* reply = nullptr;
    };

    DeliverCallRecord g_deliverCall;

    // fake impl of DeliverResourceExtFunc: echoes resType/value/payload into reply
    // and records the call into g_deliverCall
    void FakeDeliverResourceExt(uint32_t resType, int64_t value, const nlohmann::json& payload,
        nlohmann::json* reply)
    {
        g_deliverCall.callCount++;
        g_deliverCall.resType = resType;
        g_deliverCall.value = value;
        g_deliverCall.payload = payload;
        g_deliverCall.reply = reply;
        if (reply != nullptr) {
            (*reply)["resType"] = resType;
            (*reply)["value"] = value;
            (*reply)["payload"] = payload;
        }
    }

    // RAII guard: installs injected deliverResourceExtFunc_ and resets g_deliverCall on
    // construction, restores the original pointer on destruction (even if ASSERT returns early)
    class ScopedDeliverFunc {
    public:
        explicit ScopedDeliverFunc(DeliverResourceExtFunc func = &FakeDeliverResourceExt)
        {
            originFunc_ = ResSchedUtils::GetInstance().deliverResourceExtFunc_;
            ResSchedUtils::GetInstance().deliverResourceExtFunc_ = func;
            g_deliverCall = DeliverCallRecord();
        }

        ~ScopedDeliverFunc()
        {
            ResSchedUtils::GetInstance().deliverResourceExtFunc_ = originFunc_;
        }

    private:
        DeliverResourceExtFunc originFunc_ = nullptr;
    };

    // counts ReportSysEvent invocations so tests can verify whether a state
    // transition actually reported a system event
    int32_t g_reportCallCount = 0;

    void FakeReportSysEvent(Application &app, ProcessRecord &pr, uint32_t resType, int32_t state)
    {
        (void)app;
        (void)pr;
        (void)resType;
        (void)state;
        g_reportCallCount++;
    }

    // RAII guard: installs injected reportSysEventFunc_ and resets g_reportCallCount on
    // construction, restores the original pointer on destruction
    class ScopedReportFunc {
    public:
        explicit ScopedReportFunc(ReportSysEventFunc func = &FakeReportSysEvent)
        {
            originFunc_ = ResSchedUtils::GetInstance().reportSysEventFunc_;
            ResSchedUtils::GetInstance().reportSysEventFunc_ = func;
            g_reportCallCount = 0;
        }

        ~ScopedReportFunc()
        {
            ResSchedUtils::GetInstance().reportSysEventFunc_ = originFunc_;
        }

    private:
        ReportSysEventFunc originFunc_ = nullptr;
    };
} // namespace
namespace CgroupSetting {
void CGroupSchedTest::SetUpTestCase(void)
{
}

void CGroupSchedTest::TearDownTestCase(void)
{
}

void CGroupSchedTest::SetUp(void)
{
    supervisor_ = std::make_shared<Supervisor>();
}

void CGroupSchedTest::TearDown(void)
{
    supervisor_ = nullptr;
}

/**
 * @tc.name: CGroupSchedTest_schedController_002
 * @tc.desc: schedController dump test
 * @tc.type: FUNC
 * @tc.require: issuesI9BU37
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_002, Function | MediumTest | Level1)
{
    auto &schedController = SchedController::GetInstance();
    schedController.Init();
    auto processRecord = schedController.GetSupervisor()->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->runningLockState_[0] = ResType::RunninglockState::RUNNINGLOCK_STATE_ENABLE;
    processRecord->GetWindowInfoNonNull(0);
    std::vector<std::string> args = {};
    std::string result;
    schedController.Dump(args, result);

    args = { "-h" };
    result = "";
    schedController.Dump(args, result);
    EXPECT_NE(result.find("show the cgroup_sched_plugin help"), std::string::npos);

    result = "";
    args = { "-getRunningLockInfo" };
    schedController.Dump(args, result);
    EXPECT_NE(result.find("lockType"), std::string::npos);

    result = "";
    args = { "-getProcessEventInfo" };
    schedController.Dump(args, result);
    EXPECT_NE(result.find("processState"), std::string::npos);

    result = "";
    args = { "-getProcessWindowInfo" };
    schedController.Dump(args, result);
    EXPECT_NE(result.find("windowInfo"), std::string::npos);

    result = "";
    args = { "-invalid" };
    schedController.Dump(args, result);
    EXPECT_EQ(result, "");

    result = "";
    args = { "-invalid", "-error" };
    schedController.Dump(args, result);
    EXPECT_EQ(result, "");
}

/**
 * @tc.name: CGroupSchedTest_schedController_003
 * @tc.desc: schedController dlopen function test
 * @tc.type: FUNC
 * @tc.require: issuesI9BU37
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_003, Function | MediumTest | Level1)
{
    using OnPluginInitFunc = bool (*)(std::string& libName);
    using OnPluginDisableFunc = void (*)();
    using OnDispatchResourceFunc = void (*)(const std::shared_ptr<ResData>& data);
    using GetProcessGroupFunc = int (*)(const pid_t pid);
    using OnDumpFunc = void (*)(const std::vector<std::string>& args, std::string& result);
    std::string cgroupLibName = "libcgroup_sched.z.so";
    std::string errorLibName = "error.z.so";
    auto handle = dlopen(cgroupLibName.c_str(), RTLD_NOW);
    EXPECT_NE(handle, nullptr);
    OnPluginInitFunc onPluginInitFunc = reinterpret_cast<OnPluginInitFunc>(dlsym(handle, "OnPluginInit"));
    EXPECT_NE(onPluginInitFunc, nullptr);
    EXPECT_TRUE(onPluginInitFunc(cgroupLibName));
    EXPECT_FALSE(onPluginInitFunc(errorLibName));

    OnDispatchResourceFunc onDispatchResourceFunc = reinterpret_cast<OnDispatchResourceFunc>(dlsym(handle,
        "OnDispatchResource"));
    EXPECT_NE(onDispatchResourceFunc, nullptr);
    const std::shared_ptr<ResData>& data = std::make_shared<ResData>(ResType::RES_TYPE_APP_ABILITY_START,
        ResType::AppStartType::APP_COLD_START, nullptr);
    onDispatchResourceFunc(data);
    const std::shared_ptr<ResData>& dataInvalid = std::make_shared<ResData>(-1, -1, nullptr);
    onDispatchResourceFunc(dataInvalid);

    GetProcessGroupFunc getProcessGroupFunc = reinterpret_cast<GetProcessGroupFunc>(dlsym(handle, "GetProcessGroup"));
    EXPECT_NE(getProcessGroupFunc, nullptr);
    getProcessGroupFunc(1000);

    std::vector<std::string> args = {};
    std::string result;
    OnDumpFunc onDumpFunc = reinterpret_cast<OnDumpFunc>(dlsym(handle, "OnDump"));
    EXPECT_NE(onDumpFunc, nullptr);
    onDumpFunc(args, result);

    OnPluginDisableFunc onPluginDisableFunc = reinterpret_cast<OnPluginDisableFunc>(dlsym(handle, "OnPluginDisable"));
    EXPECT_NE(onPluginDisableFunc, nullptr);
    onPluginDisableFunc();
    SUCCEED();
}

/**
 * @tc.name: CGroupSchedTest_WindowStateObserver_002
 * @tc.desc: Window Mode Observer Test
 * @tc.type: FUNC
 * @tc.require: issuesI9BU37
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_004, Function | MediumTest | Level1)
{
    const std::shared_ptr<ResData>& data = std::make_shared<ResData>(ResType::RES_TYPE_APP_ABILITY_START,
        ResType::AppStartType::APP_COLD_START, nullptr);
    auto &schedController = SchedController::GetInstance();
    schedController.DispatchResource(data);
    schedController.DispatchOtherResource(ResType::RES_TYPE_REPORT_SCREEN_CAPTURE,
        ResType::AppStartType::APP_COLD_START, nullptr);
    schedController.DispatchOtherResource(ResType::RES_TYPE_AV_CODEC_STATE,
        ResType::AppStartType::APP_COLD_START, nullptr);
    schedController.DispatchOtherResource(ResType::RES_TYPE_NAP_MODE,
        ResType::AppStartType::APP_COLD_START, nullptr);
    schedController.Init();
    auto processRecord = schedController.GetSupervisor()->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->runningLockState_[0] = ResType::RunninglockState::RUNNINGLOCK_STATE_ENABLE;
    processRecord->GetWindowInfoNonNull(0);
    EXPECT_EQ(schedController.GetProcessGroup(1000), SP_UPPER_LIMIT);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_001
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_001, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::ScreenCaptureStatus::START_SCREEN_CAPTURE;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportScreenCaptureEvent(resType, value, payload);
    EXPECT_TRUE(processRecord->screenCaptureState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_002
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_002, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::ScreenCaptureStatus::START_SCREEN_CAPTURE;
    nlohmann::json payload;
    payload["saId"] = "1000";
    payload["deviceId"] = "1000";
    cgroupEventHandler->ReportAbilityStatus(resType, value, payload);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_003
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_003, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    supervisor_->InitSuperVisorContent();
    EXPECT_NE(supervisor_->appManager_, nullptr);
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    auto procRecord = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    EXPECT_NE(procRecord, nullptr);
    EXPECT_EQ(procRecord->mmiStatus_, -1);
    uint32_t resType = 0;
    int64_t value = ResType::ScreenCaptureStatus::START_SCREEN_CAPTURE;
    nlohmann::json payload;
    payload["uid"] = 1000;
    payload["pid"] = 1000;
    payload["status"] = 1;
    cgroupEventHandler->UpdateMmiStatus(resType, value, payload);
    EXPECT_EQ(procRecord->mmiStatus_, 1);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_004
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_004, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::WebVideoState::WEB_VIDEO_PLAYING_START;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportWebviewVideoState(resType, value, payload);
    EXPECT_TRUE(processRecord->videoState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_005
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_005, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::AvCodecState::CODEC_START_INFO;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    payload["instanceId"] = "1000";
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportAvCodecEvent(resType, value, payload);
    EXPECT_TRUE(processRecord->avCodecState_[1000]);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_006
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_006, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::RunninglockState::RUNNINGLOCK_STATE_ENABLE;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    payload["type"] = "1000";
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportRunningLockEvent(resType, value, payload);
#ifdef POWER_MANAGER_ENABLE
    EXPECT_TRUE(processRecord->runningLockState_[1000]);
#endif
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_007
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_007, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::WebVideoState::WEB_VIDEO_PLAYING_START;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    cgroupEventHandler->HandleSceneBoardState(resType, value, payload);
    EXPECT_TRUE(cgroupEventHandler->supervisor_->sceneBoardUidPid_.count(std::make_pair(1000, 1000)) > 0);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_008
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_008, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = ResType::RES_TYPE_COSMIC_CUBE_STATE_CHANGE;
    int64_t valueToHide = ResType::CosmicCubeState::APPLICATION_ABOUT_TO_HIDE;
    int64_t valueToAppear = ResType::CosmicCubeState::APPLICATION_ABOUT_TO_APPEAR;
    int64_t valueToRecover = ResType::CosmicCubeState::APPLICATION_ABOUT_TO_RECOVER;
    // test group with value CosmicCubeState::APPLICATION_ABOUT_TO_HIDE
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    auto app1000 = supervisor_->GetAppRecordNonNull(1000);
    auto processRecord1000 = app1000->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToHide, payload);
    EXPECT_TRUE(app1000->isCosmicCubeStateHide_);
    // test group with value CosmicCubeState::APPLICATION_ABOUT_TO_APPEAR
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToAppear, payload);
    EXPECT_FALSE(app1000->isCosmicCubeStateHide_);

    // mock payload 1 to change ground to background
    nlohmann::json payload1;
    payload1["uid"] = "1001";
    payload1["pid"] = "1001";
    auto app1001 = supervisor_->GetAppRecordNonNull(1001);
    auto processRecord1001 = app1001->GetProcessRecordNonNull(1001);
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToHide, payload1);
    EXPECT_TRUE(app1001->isCosmicCubeStateHide_);
    // mock payload 2 to change ground to background
    nlohmann::json payload2;
    payload2["uid"] = "1002";
    payload2["pid"] = "1002";
    auto app1002 = supervisor_->GetAppRecordNonNull(1002);
    auto processRecord1002 = app1002->GetProcessRecordNonNull(1002);
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToHide, payload2);
    EXPECT_TRUE(app1002->isCosmicCubeStateHide_);
    // test empty payload
    nlohmann::json emptyPayload;
    // test empty payload with CosmicCubeState::APPLICATION_ABOUT_TO_HIDE
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToHide, emptyPayload);
    EXPECT_TRUE(app1001->isCosmicCubeStateHide_);
    EXPECT_TRUE(app1002->isCosmicCubeStateHide_);
    // test empty payload with CosmicCubeState::APPLICATION_ABOUT_TO_APPEAR
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToAppear, emptyPayload);
    EXPECT_TRUE(app1001->isCosmicCubeStateHide_);
    EXPECT_TRUE(app1002->isCosmicCubeStateHide_);
    // test empty payload with CosmicCubeState::APPLICATION_ABOUT_TO_RECOVER
    cgroupEventHandler->HandleReportCosmicCubeState(resType, valueToRecover, emptyPayload);
    EXPECT_FALSE(app1001->isCosmicCubeStateHide_);
    EXPECT_FALSE(app1002->isCosmicCubeStateHide_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_009
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_009, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandle_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = ResType::WebVideoState::WEB_VIDEO_PLAYING_START;
    nlohmann::json payload;
    payload["uid"] = 1000;
    payload["bundleName"] = "test_009";
    auto app = supervisor_->GetAppRecordNonNull(1000);
    cgroupEventHandler->HandleOnAppStopped(resType, value, payload);
    EXPECT_TRUE(app);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_010
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_010, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);

    uint32_t resType = 0;
    int64_t value = 0;
    nlohmann::json payload;
    payload["uid"] = std::to_string(12121);
    payload["pid"] = std::to_string(12121);
    payload["windowId"] = std::to_string(1);
    payload["windowType"] = std::to_string(1);

    cgroupEventHandler->HandleWindowVisibilityChanged(resType, value, payload);
    value = 1;
    cgroupEventHandler->HandleWindowVisibilityChanged(resType, value, payload);

    supervisor_->GetAppRecord(12121)->RemoveProcessRecord(12121);
    EXPECT_TRUE(supervisor_->GetAppRecord(12121)->GetProcessRecord(12121) == nullptr);
    cgroupEventHandler->HandleWindowVisibilityChanged(resType, value, payload);

    supervisor_->RemoveApplication(12121);
    EXPECT_TRUE(supervisor_->GetAppRecord(12121) == nullptr);
    cgroupEventHandler->HandleWindowVisibilityChanged(resType, value, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_012
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_012, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    nlohmann::json payload = nlohmann::json::parse(
        "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", \"tid\": \"1113\", \"role\": \"1114\"}");
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1111);
    EXPECT_TRUE(app != nullptr);
    auto proc = app->GetProcessRecordNonNull(1112);
    EXPECT_TRUE(proc != nullptr);
    cgroupEventHandler->HandleReportKeyThread(1, 1, payload);

    payload = nlohmann::json::parse(
        "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", \"role\": \"1114\"}");
    cgroupEventHandler->HandleReportKeyThread(1, 1, payload);

    payload = nlohmann::json::parse(
        "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", \"tid\": \"1113\"}");
    cgroupEventHandler->HandleReportKeyThread(1, 1, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_013
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_013, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    nlohmann::json payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportWindowState(1, 1, payload);
    cgroupEventHandler->HandleReportWindowState(1, 1, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_014
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_014, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    const string payloadStr = "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", "
        "\"tid\": \"1112\", \"role\": \"2\"}";
    nlohmann::json payload = nlohmann::json::parse(payloadStr);
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 1, payload);

    payload = nlohmann::json::parse(
        "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", \"role\": \"2\"}");
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);

    payload = nlohmann::json::parse(
        "{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\", \"tid\": \"1112\"}");
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"callingUid\": \"1111\", \"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);
}

/**
 * @tc.name: CGroupSchedTest_ReportKeyThreadUidValidation
 * @tc.desc: reject spoofed or missing callingUid before creating process records
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_ReportKeyThreadUidValidation, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto app = supervisor_->GetAppRecordNonNull(1111);
    constexpr int32_t testPid = 9999;
    nlohmann::json payload = {
        { "uid", "1111" }, { "callingUid", "2222" }, { "pid", "9999" }, { "tid", "9999" }, { "role", "2" }
    };

    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);
    EXPECT_EQ(app->GetProcessRecord(testPid), nullptr);

    payload.erase("callingUid");
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);
    EXPECT_EQ(app->GetProcessRecord(testPid), nullptr);

    payload["callingUid"] = "1111";
    cgroupEventHandler->HandleReportKeyThread(ResType::RES_TYPE_REPORT_KEY_THREAD, 0, payload);
    EXPECT_NE(app->GetProcessRecord(testPid), nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_015
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_015, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1111);
    EXPECT_TRUE(app != nullptr);
    auto proc = app->GetProcessRecordNonNull(1112);
    EXPECT_TRUE(proc != nullptr);
    auto hostProcRecord = app->GetProcessRecordNonNull(1234);
    EXPECT_TRUE(hostProcRecord != nullptr);
    proc->processType_ = ProcRecordType::RENDER;
    app->AddHostProcess(1234);
    proc->hostPid_ = 1234;
    const string payloadStr =
        "{\"uid\": \"1111\", \"pid\": \"1112\", \"windowId\": \"1112\", \"state\": \"0\", \"serialNum\": \"0\"}";
    nlohmann::json payload = nlohmann::json::parse(payloadStr);
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\","
        "\"pid\": \"1112\", \"windowId\": \"1112\", \"state\": \"1\", \"serialNum\": \"0\"}");
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\", \"state\": \"0\", \"serialNum\": \"0\"}");
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\", \"windowId\": \"1112\", \"state\": \"0\"}");
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\", \"serialNum\": \"0\"}");
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportWindowState(ResType::RES_TYPE_REPORT_WINDOW_STATE, 0, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_016
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_016, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": 1111, \"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": 0, \"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": 1111, \"pid\": 0}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": 1111, \"pid\": 1112}");
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1111);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportAudioState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(1112);
    EXPECT_TRUE(proc != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_016_1
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_016_1, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;
 
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"uid\": \"1612\", \"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"uid\": 1612, \"pid\": \"1611\"}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"uid\": 0, \"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"uid\": 1612, \"pid\": 0}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
 
    payload = nlohmann::json::parse("{\"uid\": 1612, \"pid\": 1611}");
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1612);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportAudioCapTureState(ResType::RES_TYPE_INNER_AUDIO_STATE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(1611);
    EXPECT_TRUE(proc != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_017
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_017, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\"}");
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"0\", \"pid\": \"1112\"}");
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"0\"}");
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\"}");
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1111);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportWebviewAudioState(ResType::RES_TYPE_WEBVIEW_AUDIO_STATUS_CHANGE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(1112);
    EXPECT_TRUE(proc != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_018
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_018, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;

    uint32_t resType = 0;
    int64_t value = 1;
    nlohmann::json payload;
    payload["uid"] = std::to_string(2024);
    payload["pid"] = std::to_string(429);
    payload["windowId"] = std::to_string(2054);
    payload["windowType"] = std::to_string(1);

    cgroupEventHandler->HandleDrawingContentChangeWindow(resType, value, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    app->RemoveProcessRecord(429);
    EXPECT_TRUE(app->GetProcessRecord(429) == nullptr);
    cgroupEventHandler->HandleDrawingContentChangeWindow(resType, value, payload);

    cgroupEventHandler->supervisor_->RemoveApplication(2024);
    EXPECT_TRUE(cgroupEventHandler->supervisor_->GetAppRecord(2024) == nullptr);
    cgroupEventHandler->HandleDrawingContentChangeWindow(resType, value, payload);

    app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    EXPECT_TRUE(app != nullptr);
    auto proc = app->GetProcessRecordNonNull(429);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleDrawingContentChangeWindow(resType, value, payload);
    EXPECT_TRUE(proc->processDrawingState_);
    auto windowInfo = proc->GetWindowInfoNonNull(2054);
    EXPECT_TRUE(windowInfo->drawingContentState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_019
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_019, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": \"1112\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"0\", \"pid\": \"1112\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"0\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\", \"syncStatus\": \"1\"}");
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(1111);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(1112);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_REPORT_CAMERA_STATE, 0, payload);
    EXPECT_TRUE(proc->cameraState_ == 0);
    cgroupEventHandler->HandleReportHisysEvent(ResType::RES_TYPE_WIFI_CONNECT_STATE_CHANGE, 3, payload);
    EXPECT_TRUE(proc->wifiState_ == 3);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_020
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_020, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    nlohmann::json payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"429\"}");
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    EXPECT_TRUE(app != nullptr);
    auto proc = app->GetProcessRecordNonNull(429);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleWebviewScreenCapture(ResType::RES_TYPE_WEBVIEW_SCREEN_CAPTURE, 0, payload);
    EXPECT_TRUE(proc->screenCaptureState_);
    cgroupEventHandler->HandleWebviewScreenCapture(ResType::RES_TYPE_WEBVIEW_SCREEN_CAPTURE, 1, payload);
    EXPECT_FALSE(proc->screenCaptureState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_021
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_021, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto tmp = cgroupEventHandler->supervisor_;
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    cgroupEventHandler->supervisor_ = nullptr;

    uid_t uid = 1000;
    pid_t pid = 1234;
    int32_t hostPid = 2024;
    std::string bundleName = "com.ohos.test";
    std::string abilityName = "MainAbility";
    uint32_t windowType = 1;
    uint64_t displayId = 1;
    uint32_t windowId = 1;
    uint32_t recordId = 1111;
    int32_t appState = (int32_t)AppExecFwk::ApplicationState::APP_STATE_CREATE;
    int32_t abilityState = (int32_t)AppExecFwk::AbilityState::ABILITY_STATE_BACKGROUND;
    int32_t abilityType = (int32_t)AppExecFwk::AbilityType::UNKNOWN;
    int32_t extensionState = (int32_t)AppExecFwk::ExtensionState::EXTENSION_STATE_CREATE;
    int32_t typeId = (int32_t)BackgroundTaskMgr::BackgroundMode::DATA_TRANSFER;
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    bool isVisible = true;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = bundleName;
    payload["abilityName"] = abilityName;
    payload["state"] = appState;
    payload["recordId"] = std::to_string(recordId);
    payload["abilityState"] = std::to_string(abilityState);
    payload["abilityType"] = std::to_string(abilityType);
    payload["extensionState"] = std::to_string(extensionState);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["hostPid"] = std::to_string(hostPid);
    payload["callerUid"] = std::to_string(0);
    cgroupEventHandler->HandleProcessStateChangedEx(resType, value, payload);
    cgroupEventHandler->HandleApplicationStateChanged(resType, value, payload);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);
    cgroupEventHandler->HandleExtensionStateChanged(resType, value, payload);
    cgroupEventHandler->HandleTransientTaskStart(uid, pid, bundleName);
    cgroupEventHandler->HandleTransientTaskEnd(uid, pid, bundleName);
    cgroupEventHandler->HandleContinuousTaskUpdate(uid, pid, {typeId}, value);
    cgroupEventHandler->HandleContinuousTaskCancel(uid, pid, value);

    cgroupEventHandler->supervisor_ = tmp;
    SUCCEED();
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_022
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_022, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(2000);
    payload["bundleName"] = "com.ohos.test";
    payload["state"] = std::to_string((int32_t)AppExecFwk::ApplicationState::APP_STATE_FOREGROUND);
    cgroupEventHandler->HandleProcessStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_023
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_023, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(2000);
    payload["bundleName"] = "com.ohos.test";
    payload["state"] = std::to_string((int32_t)AppExecFwk::ApplicationState::APP_STATE_FOREGROUND);
    cgroupEventHandler->HandleApplicationStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_024
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_024, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(2000);
    payload["bundleName"] = "com.ohos.test";
    payload["state"] = std::to_string((int32_t)AppExecFwk::ApplicationState::APP_STATE_FOREGROUND);
    cgroupEventHandler->HandleApplicationStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);

    payload["state"] = std::to_string((int32_t)AppExecFwk::ApplicationState::APP_STATE_TERMINATED);
    cgroupEventHandler->HandleApplicationStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_025
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_025, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["abilityName"] = "MainAbility";
    payload["recordId"] = std::to_string(1111);
    payload["abilityState"] = std::to_string((int32_t)AppExecFwk::AbilityState::ABILITY_STATE_FOREGROUND);
    payload["abilityType"] = std::to_string((int32_t)AppExecFwk::AbilityType::PAGE);
    payload["callerUid"] = std::to_string(0);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->GetAbilityInfo(1111) != nullptr);

    payload["abilityState"] = std::to_string((int32_t)AppExecFwk::AbilityState::ABILITY_STATE_TERMINATED);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->GetAbilityInfo(1111) == nullptr);

    supervisor_->GetAppRecord(1000)->RemoveProcessRecord(1234);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) == nullptr);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);

    supervisor_->RemoveApplication(1000);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
    cgroupEventHandler->HandleAbilityStateChanged(resType, value, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_026
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_026, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["abilityName"] = "ExtensionAbility";
    payload["recordId"] = std::to_string(1111);
    payload["extensionState"] = std::to_string((int32_t)AppExecFwk::ExtensionState::EXTENSION_STATE_READY);
    payload["abilityType"] = std::to_string((int32_t)AppExecFwk::AbilityType::EXTENSION);

    cgroupEventHandler->HandleExtensionStateChanged(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->GetAbilityInfo(1111) != nullptr);

    payload["extensionState"] = std::to_string((int32_t)AppExecFwk::ExtensionState::EXTENSION_STATE_TERMINATED);
    cgroupEventHandler->HandleExtensionStateChanged(resType, value, payload);

    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->GetAbilityInfo(1111) == nullptr);

    supervisor_->GetAppRecord(1000)->RemoveProcessRecord(1234);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) == nullptr);
    cgroupEventHandler->HandleExtensionStateChanged(resType, value, payload);

    supervisor_->RemoveApplication(1000);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
    cgroupEventHandler->HandleExtensionStateChanged(resType, value, payload);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_027
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_027, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    payload["processName"] = "com.ohos.test1";
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) != nullptr);
    EXPECT_FALSE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->processType_ == ProcRecordType::RENDER);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->GetName() == "com.ohos.test1");
    payload["pid"] = std::to_string(23456);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);
    payload["pid"] = std::to_string(45678);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::EXTENSION);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);
    payload["pid"] = std::to_string(67890);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::GPU);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);
    payload["pid"] = std::to_string(1234);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    payload["pid"] = std::to_string(23456);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    payload["pid"] = std::to_string(45678);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    payload["pid"] = std::to_string(67891);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    payload["pid"] = std::to_string(67890);
    cgroupEventHandler->HandleProcessDied(resType, value, payload);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) == nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_028
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_028, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    cgroupEventHandler->HandleTransientTaskStart(1000, 1234, "com.ohos.test");
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) == nullptr);
    cgroupEventHandler->HandleTransientTaskEnd(1000, 1234, "com.ohos.test");
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) == nullptr);

    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    payload["bundleName"] = "com.ohos.test";
    payload["hostPid"] = std::to_string(2024);
    payload["extensionType"] = std::to_string(INVALID_EXTENSION_TYPE);
    payload["processType"] = std::to_string((int32_t)AppExecFwk::ProcessType::NORMAL);
    payload["preloadMode"] = std::to_string(0);
    cgroupEventHandler->HandleProcessCreated(resType, value, payload);
    cgroupEventHandler->HandleTransientTaskStart(1000, 1234, "com.ohos.test");
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->runningTransientTask_);
    cgroupEventHandler->HandleTransientTaskEnd(1000, 1234, "com.ohos.test");
    EXPECT_TRUE(!supervisor_->GetAppRecord(1000)->GetProcessRecord(1234)->runningTransientTask_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_029
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_029, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    int32_t abilityId = 1;
    cgroupEventHandler->HandleContinuousTaskCancel(1000, 1234, abilityId);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000) != nullptr);
    EXPECT_TRUE(supervisor_->GetAppRecord(1000)->GetProcessRecord(1234) == nullptr);

    cgroupEventHandler->HandleContinuousTaskUpdate(1000,
        1234, {(int32_t)BackgroundTaskMgr::BackgroundMode::AUDIO_PLAYBACK}, abilityId);
    auto proc = supervisor_->GetAppRecord(1000)->GetProcessRecord(1234);
    EXPECT_TRUE(proc->continuousTaskFlag_ == (1 << (int32_t)BackgroundTaskMgr::BackgroundMode::AUDIO_PLAYBACK));

    cgroupEventHandler->HandleContinuousTaskCancel(1000, 1234, abilityId);
    EXPECT_TRUE(proc->continuousTaskFlag_ == 0);

    cgroupEventHandler->HandleContinuousTaskUpdate(1000, 1234,
        {(int32_t)BackgroundTaskMgr::BackgroundMode::AUDIO_PLAYBACK,
        (int32_t)BackgroundTaskMgr::BackgroundMode::MULTI_DEVICE_CONNECTION}, abilityId);
    EXPECT_TRUE(proc->continuousTaskFlag_ == 68);
    
    cgroupEventHandler->HandleContinuousTaskUpdate(1000, 1234,
        {(int32_t)BackgroundTaskMgr::BackgroundMode::AUDIO_PLAYBACK}, abilityId);
    EXPECT_TRUE(proc->continuousTaskFlag_ == 4);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_030
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_030, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto tmp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"uid\": \"1111\", \"pid\": \"1112\"}");
    cgroupEventHandler->HandleSceneBoardState(ResType::RES_TYPE_REPORT_SCENE_BOARD, 1112, payload);
    cgroupEventHandler->supervisor_ = tmp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"uid\": \"1111\"}");
    cgroupEventHandler->HandleSceneBoardState(ResType::RES_TYPE_REPORT_SCENE_BOARD, 1112, payload);

    payload = nlohmann::json::parse("{\"uid\": \"1111\","
        "\"pid\": \"1113\", \"tid\": \"1112\", \"bundleNum\": \"0\"}");
    cgroupEventHandler->HandleSceneBoardState(ResType::RES_TYPE_REPORT_SCENE_BOARD, 1112, payload);
    EXPECT_TRUE(cgroupEventHandler->supervisor_->sceneBoardUidPid_.count(std::make_pair(1111, 1113)) > 0);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_031
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_031, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"pid\": \"429\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": \"429\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"0\", \"pid\": \"429\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"0\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"429\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(429);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);
    EXPECT_FALSE(proc->runningLockState_[1234]);
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 2, payload);
    EXPECT_FALSE(proc->runningLockState_[1234]);
    cgroupEventHandler->HandleReportRunningLockEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 3, payload);
    EXPECT_FALSE(proc->runningLockState_[1234]);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_032
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_032, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto temp = cgroupEventHandler->supervisor_;
    cgroupEventHandler->supervisor_ = nullptr;
    nlohmann::json payload = nlohmann::json::parse("{\"pid\": \"2024\", \"type\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_RUNNINGLOCK_STATE, 0, payload);
    cgroupEventHandler->supervisor_ = temp;

    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    payload = nlohmann::json::parse("{\"pid\": \"2024\", \"instanceId\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"instanceId\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"429\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"0\", \"pid\": \"429\", \"instanceId\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"0\", \"instanceId\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);

    payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"429\", \"instanceId\": \"1234\"}");
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    EXPECT_TRUE(app != nullptr);
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);
    auto proc = app->GetProcessRecordNonNull(429);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 0, payload);
    EXPECT_TRUE(proc->avCodecState_[1234]);
    cgroupEventHandler->HandleReportAvCodecEvent(ResType::RES_TYPE_AV_CODEC_STATE, 1, payload);
    EXPECT_FALSE(proc->avCodecState_[1234]);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_033
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_033, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    nlohmann::json payload = nlohmann::json::parse("{\"uid\": \"2024\", \"pid\": \"429\"}");
    auto app = cgroupEventHandler->supervisor_->GetAppRecordNonNull(2024);
    EXPECT_TRUE(app != nullptr);
    auto proc = app->GetProcessRecordNonNull(429);
    EXPECT_TRUE(proc != nullptr);

    cgroupEventHandler->HandleReportWebviewVideoState(ResType::RES_TYPE_WEBVIEW_VIDEO_STATUS_CHANGE, 0, payload);
    EXPECT_TRUE(proc->videoState_);
    cgroupEventHandler->HandleReportWebviewVideoState(ResType::RES_TYPE_WEBVIEW_VIDEO_STATUS_CHANGE, 1, payload);
    EXPECT_FALSE(proc->videoState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_034
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_034, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_TRUE(cgroupEventHandler->supervisor_ != nullptr);
    uint32_t windowType = 1;
    uint64_t displayId = 1;
    uint32_t windowId = 1;
    nlohmann::json payload;
    uid_t uidMain = 1000;
    pid_t pidMain = 1234;
    cgroupEventHandler->HandleFocusedWindow(windowId, windowType, displayId, pidMain, uidMain);
    auto appMain = supervisor_->GetAppRecordNonNull(uidMain);
    EXPECT_TRUE(appMain->focusedProcess_ != nullptr);
    uid_t uidSec = 1001;
    pid_t pidSec = 1235;
    cgroupEventHandler->HandleFocusedWindow(windowId, windowType, displayId, pidSec, uidSec);
    EXPECT_TRUE(appMain->focusedProcess_ != nullptr);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_035
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB0CYC
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_035, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    EXPECT_NE(cgroupEventHandler->supervisor_, nullptr);
    uint32_t resType = 0;
    int64_t value = 0;
    nlohmann::json payload;
    payload["uid"] = "1000";
    payload["pid"] = "1000";
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    cgroupEventHandler->HandleReportBluetoothConnectState(resType, value, payload);
    EXPECT_TRUE(processRecord->bluetoothState_ == 0);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_036
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_036, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_RUNNINGLOCK_STATE;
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
 * @tc.name: CGroupSchedTest_CgroupEventHandler_037
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_037, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_DRAG_STATUS_BAR;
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
 * @tc.name: CGroupSchedTest_CgroupEventHandler_038
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_038, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_SCENE_BOARD;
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
 * @tc.name: CGroupSchedTest_CgroupEventHandler_039
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_039, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_KEY_THREAD;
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
 * @tc.name: CGroupSchedTest_CgroupEventHandler_040
 * @tc.desc: cgroup event handler Test
 * @tc.type: FUNC
 * @tc.require: issuesIB3UW9
 * @tc.desc:
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_040, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    uint32_t resType = ResType::RES_TYPE_REPORT_WINDOW_STATE;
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
 * @tc.name: CGroupSchedTest_SchedController_DeliverResource_001
 * @tc.desc: DeliverResource with non-null reply forwards resType/value/payload to
 *           DeliverResourceExt and echoes result into reply
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_DeliverResource_001, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard;
    nlohmann::json reply;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    auto data = std::make_shared<ResData>(resType, value, payload, reply);

    auto ret = SchedController::GetInstance().DeliverResource(data);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_deliverCall.callCount, 1);
    EXPECT_EQ(g_deliverCall.resType, resType);
    EXPECT_EQ(g_deliverCall.value, value);
    EXPECT_EQ(g_deliverCall.payload, payload);
    EXPECT_EQ(reply["resType"], resType);
    EXPECT_EQ(reply["value"], value);
    EXPECT_EQ(reply["payload"], payload);
    EXPECT_EQ(g_deliverCall.reply, &reply);
}

/**
 * @tc.name: CGroupSchedTest_SchedController_DeliverResource_002
 * @tc.desc: DeliverResource with null reply still forwards the call downstream
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_DeliverResource_002, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    auto data = std::make_shared<ResData>(resType, value, payload);
    EXPECT_EQ(data->reply, nullptr);

    auto ret = SchedController::GetInstance().DeliverResource(data);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_deliverCall.callCount, 1);
    EXPECT_EQ(g_deliverCall.resType, resType);
    EXPECT_EQ(g_deliverCall.value, value);
    EXPECT_EQ(g_deliverCall.reply, nullptr);
}

/**
 * @tc.name: CGroupSchedTest_SchedController_DeliverResource_003
 * @tc.desc: DeliverResource returns 0 without calling downstream when
 *           deliverResourceExtFunc_ is nullptr, reply keeps its sentinel value
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_DeliverResource_003, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard(nullptr);
    nlohmann::json reply;
    reply["sentinel"] = "unchanged";
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    auto data = std::make_shared<ResData>(resType, value, payload, reply);

    auto ret = SchedController::GetInstance().DeliverResource(data);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_deliverCall.callCount, 0);
    EXPECT_EQ(reply["sentinel"], "unchanged");
}

/**
 * @tc.name: CGroupSchedTest_SchedController_DeliverResource_004
 * @tc.desc: DeliverResource passes the caller's reply pointer identity downstream
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_DeliverResource_004, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard;
    nlohmann::json reply;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    auto data = std::make_shared<ResData>(resType, value, payload, reply);
    EXPECT_EQ(data->reply, &reply);

    auto ret = SchedController::GetInstance().DeliverResource(data);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_deliverCall.callCount, 1);
    EXPECT_EQ(g_deliverCall.reply, &reply);
    EXPECT_EQ(g_deliverCall.reply, data->reply);
}

/**
 * @tc.name: CGroupSchedTest_SchedController_DeliverResource_005
 * @tc.desc: DeliverResource forwards int64 boundary values INT64_MIN and INT64_MAX exactly
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_SchedController_DeliverResource_005, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    auto &schedController = SchedController::GetInstance();

    auto retMin = schedController.DeliverResource(std::make_shared<ResData>(resType, INT64_MIN, payload));
    EXPECT_EQ(retMin, 0);
    EXPECT_EQ(g_deliverCall.callCount, 1);
    EXPECT_EQ(g_deliverCall.value, INT64_MIN);

    auto retMax = schedController.DeliverResource(std::make_shared<ResData>(resType, INT64_MAX, payload));
    EXPECT_EQ(retMax, 0);
    EXPECT_EQ(g_deliverCall.callCount, 2);
    EXPECT_EQ(g_deliverCall.value, INT64_MAX);
}

/**
 * @tc.name: CGroupSchedTest_OnDeliverResource_001
 * @tc.desc: exported symbol OnDeliverResource of libcgroup_sched.z.so forwards the
 *           deliver request to DeliverResourceExt and echoes result into reply
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_OnDeliverResource_001, Function | MediumTest | Level1)
{
    ScopedDeliverFunc guard;
    using OnDeliverResourceFunc = int32_t (*)(const std::shared_ptr<ResData>&);
    auto handle = dlopen("libcgroup_sched.z.so", RTLD_NOW);
    ASSERT_NE(handle, nullptr);
    auto onDeliverResource = reinterpret_cast<OnDeliverResourceFunc>(dlsym(handle, "OnDeliverResource"));
    ASSERT_NE(onDeliverResource, nullptr);

    nlohmann::json reply;
    nlohmann::json payload;
    payload["uid"] = std::to_string(1000);
    payload["pid"] = std::to_string(1234);
    uint32_t resType = ResType::RES_TYPE_REPORT_RENDER_THREAD;
    int64_t value = 1235;
    auto data = std::make_shared<ResData>(resType, value, payload, reply);

    auto ret = onDeliverResource(data);

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(g_deliverCall.callCount, 1);
    EXPECT_EQ(g_deliverCall.resType, resType);
    EXPECT_EQ(g_deliverCall.value, value);
    EXPECT_EQ(reply["resType"], resType);
    EXPECT_EQ(reply["value"], value);
    dlclose(handle);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_001
 * @tc.desc: HandleReportWebSubWinTaskStatus returns early without crash when
 *           supervisor_ is nullptr, no process record is affected
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_001, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    EXPECT_EQ(cgroupEventHandler->supervisor_, nullptr);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    // pre-set a non-default state so the assertion below detects any unintended mutation
    processRecord->webSubWinTaskState_ = true;
    nlohmann::json payload;
    payload["pid"] = "1000";
    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_EQ(cgroupEventHandler->supervisor_, nullptr);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_002
 * @tc.desc: HandleReportWebSubWinTaskStatus returns early when payload does not
 *           contain a string "pid" field, process state keeps unchanged
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_002, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->webSubWinTaskState_ = true;
    nlohmann::json payload;
    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_STOP, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_003
 * @tc.desc: HandleReportWebSubWinTaskStatus returns early when parsed pid <= 0,
 *           process state keeps unchanged
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_003, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->webSubWinTaskState_ = true;
    nlohmann::json payload;
    payload["pid"] = "0";
    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
    payload["pid"] = "-1";
    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_004
 * @tc.desc: HandleReportWebSubWinTaskStatus returns early without crash when no
 *           process record matches the reported pid, existing records unaffected
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_004, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    // pre-set a non-default state so the assertion below detects any unintended mutation
    processRecord->webSubWinTaskState_ = true;
    nlohmann::json payload;
    payload["pid"] = "4321"; // no such process record
    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_005
 * @tc.desc: HandleReportWebSubWinTaskStatus sets webSubWinTaskState_ to true on START
 *           and posts the delayed check task on the singleton handler
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_005, Function | MediumTest | Level1)
{
    auto &schedController = SchedController::GetInstance();
    schedController.Init();
    ASSERT_NE(schedController.GetCgroupEventHandler(), nullptr);

    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    int32_t pid = 1000;
    int32_t uid = 1000;
    nlohmann::json payload;
    payload["pid"] = std::to_string(pid);

    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);

    // cleanup: cancel the pending delayed task on the singleton handler, the task
    // captures the raw `this` of the local handler which dies at test end
    std::string taskName = "webSubWinTask" + std::to_string(pid) + std::to_string(uid);
    schedController.GetCgroupEventHandler()->RemoveTask(taskName);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_006
 * @tc.desc: HandleReportWebSubWinTaskStatus resets webSubWinTaskState_ to false on
 *           STOP, no delayed check task is expected to be posted
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_006, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    nlohmann::json payload;
    payload["pid"] = "1000";

    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_START, payload);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);

    cgroupEventHandler->HandleReportWebSubWinTaskStatus(
        ResType::RES_TYPE_WEB_SUBWIN_TASK, ResType::WebSubwinCall::WEB_SUBWIN_CALL_STOP, payload);
    EXPECT_FALSE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_007
 * @tc.desc: CheckWebSubWinTaskStatus returns early without crash when
 *           supervisor_ is nullptr, no process record is affected
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_007, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    EXPECT_EQ(cgroupEventHandler->supervisor_, nullptr);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    // pre-set a non-default state so the assertion below detects any unintended mutation
    processRecord->webSubWinTaskState_ = true;
    cgroupEventHandler->CheckWebSubWinTaskStatus(ResType::RES_TYPE_WEB_SUBWIN_TASK, 1000, 1000);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_008
 * @tc.desc: CheckWebSubWinTaskStatus returns early without crash when neither the
 *           app record nor the process record exists for the given uid/pid
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_008, Function | MediumTest | Level1)
{
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->webSubWinTaskState_ = true;
    // uid without app record
    cgroupEventHandler->CheckWebSubWinTaskStatus(ResType::RES_TYPE_WEB_SUBWIN_TASK, 4321, 4321);
    // app record exists but pid record does not
    supervisor_->GetAppRecordNonNull(2000);
    cgroupEventHandler->CheckWebSubWinTaskStatus(ResType::RES_TYPE_WEB_SUBWIN_TASK, 2000, 2222);
    EXPECT_TRUE(processRecord->webSubWinTaskState_);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_009
 * @tc.desc: CheckWebSubWinTaskStatus resets webSubWinTaskState_ from true to false
 *           when the delayed check fires on a started web subwin task
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_009, Function | MediumTest | Level1)
{
    ScopedReportFunc reportGuard;
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->webSubWinTaskState_ = true;
    cgroupEventHandler->CheckWebSubWinTaskStatus(ResType::RES_TYPE_WEB_SUBWIN_TASK, 1000, 1000);
    EXPECT_FALSE(processRecord->webSubWinTaskState_);
    // a true -> false transition on timeout must report the state change downstream
    EXPECT_EQ(g_reportCallCount, 1);
}

/**
 * @tc.name: CGroupSchedTest_CgroupEventHandler_WebSubWinTask_010
 * @tc.desc: CheckWebSubWinTaskStatus keeps webSubWinTaskState_ false when the task
 *           was not started, no state change or report happens
 * @tc.type: FUNC
 */
HWTEST_F(CGroupSchedTest, CGroupSchedTest_CgroupEventHandler_WebSubWinTask_010, Function | MediumTest | Level1)
{
    ScopedReportFunc reportGuard;
    auto cgroupEventHandler = std::make_shared<CgroupEventHandler>("CgroupEventHandler_unittest");
    cgroupEventHandler->SetSupervisor(supervisor_);
    auto processRecord = supervisor_->GetAppRecordNonNull(1000)->GetProcessRecordNonNull(1000);
    processRecord->webSubWinTaskState_ = false;
    cgroupEventHandler->CheckWebSubWinTaskStatus(ResType::RES_TYPE_WEB_SUBWIN_TASK, 1000, 1000);
    EXPECT_FALSE(processRecord->webSubWinTaskState_);
    // task was never started, so no state transition and no report must happen
    EXPECT_EQ(g_reportCallCount, 0);
}
} // namespace CgroupSetting
} // namespace ResourceSchedule
} // namespace OHOS
