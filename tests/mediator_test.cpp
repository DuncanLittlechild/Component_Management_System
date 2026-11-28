#include "gtest/gtest.h"
#include "CMS/recorders/MaintenanceAlertMediator.h"
#include "CMS/recorders/MaintenanceEventMediator.h"

#if PRODUCTION_BUILD ==0
////////////////////////////
/////  MEDIATOR TESTS //////
////////////////////////////
class MediatorTest : public ::testing::Test
{
protected:
    MaintenanceEventMediator mEventMediator{};
    MaintenanceAlertMediator mAlertMediator{};
};

class MockStrategy : public CheckingStrategy
{
public:
    std::vector<CycleEventData> record{};
    int cycleCount{0};
    void AddStressCycle (const CycleEventData& data)
    {
        record.push_back(data);
        ++cycleCount;
    }

    // Initialises all variables needed for a particular strategy to work
    void PopulateMaterialDataFields(const ComponentMaterialData&)
    {

    }
};

class MediatorStratTest : public MediatorTest
{
public:
    MediatorStratTest()
    {
        mEventMediator.SetCheckingStrategy(&cStrat);
    }
    MockStrategy cStrat{};
};

TEST_F(MediatorTest, UEM01)
{
    mEventMediator.AddStressEvent(StressEventData{"", 1.0});
    EXPECT_NEAR(mEventMediator.GetMaxStress(), 1.0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMinStress(), 1.0, 0.01);
}

TEST_F(MediatorTest, UEM02)
{
    mEventMediator.AddStressEvent(StressEventData{"", 1.0});
    mEventMediator.AddStressEvent(StressEventData{"", 2.0});
    EXPECT_NEAR(mEventMediator.GetMaxStress(), 2.0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMinStress(), 1.0, 0.01);
}

TEST_F(MediatorTest, UEM03)
{
    mEventMediator.CycleComplete();
    EXPECT_NEAR(mEventMediator.GetMaxStress(), .0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMinStress(), .0, 0.01);
    EXPECT_EQ(mEventMediator.GetStressEvents().size(), 0);
}

TEST_F(MediatorStratTest, UEM04)
{
    mEventMediator.AddStressEvent(StressEventData{"", 1.0});
    EXPECT_EQ(cStrat.cycleCount, 1);
    EXPECT_EQ(cStrat.record.size(), 1);
    EXPECT_NEAR(cStrat.record[0].stressMin, 1.0, 0.01);
    EXPECT_NEAR(cStrat.record[0].stressMax, 1.0, 0.01);
    EXPECT_EQ(mEventMediator.GetStressEvents().size(), 0);
    EXPECT_NEAR(mEventMediator.GetMinStress(), 0.0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMaxStress(), 0.0, 0.01);
}

TEST_F(MediatorStratTest, UEM05)
{
    mEventMediator.AddStressEvent(StressEventData{"", 1.0});
    mEventMediator.CycleComplete();
    mEventMediator.AddStressEvent(StressEventData{"", 1.0});
    mEventMediator.AddStressEvent(StressEventData{"", 2.0});
    mEventMediator.CycleComplete();
    EXPECT_EQ(cStrat.cycleCount, 2);
    EXPECT_EQ(cStrat.record.size(), 2);
    EXPECT_NEAR(cStrat.record[0].stressMin, 1.0, 0.01);
    EXPECT_NEAR(cStrat.record[0].stressMax, 1.0, 0.01);
    EXPECT_NEAR(cStrat.record[1].stressMin, 1.0, 0.01);
    EXPECT_NEAR(cStrat.record[1].stressMax, 2.0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMinStress(), 0.0, 0.01);
    EXPECT_NEAR(mEventMediator.GetMaxStress(), 0.0, 0.01);
}

TEST_F(MediatorTest, UAM01)
{
    EXPECT_THROW(mAlertMediator.RecordAlert(AlertData{MaintenancePriority::PRIORITY_MIN, ""}), std::runtime_error);
}

#endif