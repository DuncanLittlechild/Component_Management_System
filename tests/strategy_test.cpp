#include "gtest/gtest.h"
#include "CMS/checking_strategy/StressStrategy.cpp"
#include "CMS/checking_strategy/CrackStrategy.cpp"
#include "CMS/components//FuelPumpComponentData.h"


#if PRODUCTION_BUILD == 0
////////////////////////////////////
/////  CHECKINGSTRATEGY TESTS //////
////////////////////////////////////
class CheckingStrategyTest : public ::testing::Test
{
protected:
    CheckingStrategyTest()
    {
        stressStrategy.PopulateMaterialDataFields(FuelPump::materialData);
        crackStrategy.PopulateMaterialDataFields(FuelPump::materialData);
    }
    StressStrategy stressStrategy{};
    CrackStrategy crackStrategy{};
};

class MockAlertMediator : public AlertMediator
{
public:
    std::vector<AlertData> record {};
    void RecordAlert(const AlertData& data)
    {
        record.push_back(data);
    }
};

class CheckingStrategyMedTest : public CheckingStrategyTest
{
protected:
    CheckingStrategyMedTest()
    {
        stressStrategy.SetAlertMediator(&stressMediator);
        crackStrategy.SetAlertMediator(&crackMediator);
    }
    MockAlertMediator stressMediator{};
    MockAlertMediator crackMediator{};
};

TEST_F(CheckingStrategyTest, US01)
{
    stressStrategy.AddStressCycle(CycleEventData{"",1.0, 0.0f});
    EXPECT_NEAR(stressStrategy.GetDamageFactor(), 0.06, 0.01);
}

TEST_F(CheckingStrategyTest, US02)
{
    stressStrategy.AddStressCycle(CycleEventData{"",5.0, 0.0f});
    EXPECT_NEAR(stressStrategy.GetDamageFactor(), 1.0, 0.01);
}

TEST_F(CheckingStrategyTest, US03)
{
    std::array<double, 5> cycles {1., 2., 3., 4., 5.};
    for(auto c : cycles)
    {
        stressStrategy.AddStressCycle(CycleEventData{"",c, 0.0f});
    }
    EXPECT_NEAR(stressStrategy.GetDamageFactor(), 1.93, 0.01);
}

TEST_F(CheckingStrategyTest, US04)
{
    crackStrategy.AddStressCycle(CycleEventData{"",1., 0.0f});

    EXPECT_NEAR(crackStrategy.GetDamageFactor(), .25, 0.01);
}

TEST_F(CheckingStrategyTest, US05)
{
    crackStrategy.AddStressCycle(CycleEventData{"",5., 0.0f});

    EXPECT_NEAR(crackStrategy.GetDamageFactor(), .75, 0.01);
}

TEST_F(CheckingStrategyTest, US06)
{
    std::array<double, 5> cycles {1., 2., 3., 4., 5.};
    for(auto c : cycles)
    {
        crackStrategy.AddStressCycle(CycleEventData{"",c, 0.0f});
    }
    EXPECT_NEAR(crackStrategy.GetDamageFactor(), 2., 0.01);
}

TEST_F(CheckingStrategyTest, US07)
{
    stressStrategy.AddStressCycle(CycleEventData{"",-1., -2.});

    crackStrategy.AddStressCycle(CycleEventData{"",-1., -2.});

    EXPECT_NEAR(stressStrategy.GetDamageFactor(), .0, 0.01);
    EXPECT_NEAR(crackStrategy.GetDamageFactor(), .0, 0.01);
}

TEST_F(CheckingStrategyTest, US08)
{
    stressStrategy.AddStressCycle(CycleEventData{"",1., 2.});

    crackStrategy.AddStressCycle(CycleEventData{"",1., 2.});

    EXPECT_NEAR(stressStrategy.GetDamageFactor(), .0, 0.01);
    EXPECT_NEAR(crackStrategy.GetDamageFactor(), .0, 0.01);
}

TEST_F(CheckingStrategyMedTest, US09)
{
    stressStrategy.AddStressCycle(CycleEventData{"",1.0, 0.0f});
    EXPECT_EQ(stressMediator.record.size(), 0);
}

TEST_F(CheckingStrategyMedTest, US10)
{
    stressStrategy.AddStressCycle(CycleEventData{"",5.0, 0.0f});
    EXPECT_EQ(stressMediator.record.size(), 1);
    EXPECT_EQ(stressMediator.record[0].priority, MaintenancePriority::CRITICAL);
}

TEST_F(CheckingStrategyMedTest, US11)
{
    std::array<double, 5> cycles {1., 2., 3., 4., 5.};
    for(auto c : cycles)
    {
        stressStrategy.AddStressCycle(CycleEventData{"",c, 0.0f});
    }
    EXPECT_EQ(stressMediator.record.size(), 2);
    EXPECT_EQ(stressMediator.record[0].priority, MaintenancePriority::VERY_HIGH);

    EXPECT_EQ(stressMediator.record[1].priority, MaintenancePriority::CRITICAL);
}

TEST_F(CheckingStrategyMedTest, US12)
{
    crackStrategy.AddStressCycle(CycleEventData{"",1., 0.0f});

    EXPECT_EQ(crackMediator.record.size(), 0);
}

TEST_F(CheckingStrategyMedTest, US13)
{
    crackStrategy.AddStressCycle(CycleEventData{"",5., 0.0f});

    EXPECT_EQ(crackMediator.record.size(), 1);

    EXPECT_EQ(crackMediator.record[0].priority, MaintenancePriority::MED);
}

TEST_F(CheckingStrategyMedTest, US14)
{
    std::array<double, 5> cycles {1., 2., 3., 4., 5.};
    for(auto c : cycles)
    {
        crackStrategy.AddStressCycle(CycleEventData{"",c, 0.0f});
    }
    EXPECT_EQ(crackMediator.record.size(), 3);

    EXPECT_EQ(crackMediator.record[0].priority, MaintenancePriority::VERY_HIGH);
    EXPECT_EQ(crackMediator.record[1].priority, MaintenancePriority::CRITICAL);
    EXPECT_EQ(crackMediator.record[2].priority, MaintenancePriority::CRITICAL);
}

TEST_F(CheckingStrategyMedTest, US15)
{
    stressStrategy.AddStressCycle(CycleEventData{"",-1., -2.});

    crackStrategy.AddStressCycle(CycleEventData{"",-1., -2.});

    EXPECT_EQ(stressMediator.record.size(), 0);
    EXPECT_EQ(crackMediator.record.size(), 0);
}
#endif