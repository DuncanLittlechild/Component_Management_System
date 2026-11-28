#include "gtest/gtest.h"
#include "CMS/alerts/AlertManager.h"
#include "CMS/alerts/PopupAlert.h"
#include "CMS/alerts/EmailAlert.h"



#if PRODUCTION_BUILD == 0

////////////////////////////////
/////  ALERTMANAGER TESTS //////
////////////////////////////////

class AlertManagerTest : public ::testing::Test
{
protected:
    std::unique_ptr<AlertManager> alertManager {AlertManager::Factory()};
};

constexpr std::size_t POPUPIDX {0};
constexpr std::size_t EMAILIDX {1};

// Verify that the assumptions about where each alert type are stored are correct
TEST_F(AlertManagerTest, Verify_assumptions_AlertManager)
{
    PopupAlert* popup {dynamic_cast<PopupAlert*>(alertManager->GetAlerts()[POPUPIDX].get())};
    EmailAlert* email {dynamic_cast<EmailAlert*>(alertManager->GetAlerts()[EMAILIDX].get())};

    EXPECT_TRUE(popup != nullptr);
    EXPECT_TRUE(email != nullptr);
}

TEST_F(AlertManagerTest, UA01)
{
    alertManager->ProcessAlertData(AlertData{MaintenancePriority::NONE, ""});
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 0);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 0);
}

TEST_F(AlertManagerTest, UA02)
{
    alertManager->ProcessAlertData(AlertData{MaintenancePriority::ROUTINE, ""});
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 1);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 0);
}

TEST_F(AlertManagerTest, UA03)
{
    alertManager->ProcessAlertData(AlertData{MaintenancePriority::CRITICAL, ""});
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 1);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 1);
}

TEST_F(AlertManagerTest, UA04)
{
    alertManager->ProcessAlertData(AlertData{static_cast<MaintenancePriority::Type>(MaintenancePriority::CRITICAL + 1), ""});
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 0);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 0);
}

TEST_F(AlertManagerTest, UA05)
{
    alertManager->ProcessAlertData(AlertData{static_cast<MaintenancePriority::Type>(MaintenancePriority::NONE - 1), ""});
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 0);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 0);
}

TEST_F(AlertManagerTest, UA06)
{
    using namespace MaintenancePriority;
    std::array<Type, 5> alertTypes {NONE, ROUTINE, MED, HIGH, CRITICAL};
    for(auto& type : alertTypes)
    {
        alertManager->ProcessAlertData(AlertData{type, ""});       
    }
    EXPECT_EQ(alertManager->GetAlerts()[POPUPIDX].get()->alertCount, 5);
    EXPECT_EQ(alertManager->GetAlerts()[EMAILIDX].get()->alertCount, 4);
}
#endif