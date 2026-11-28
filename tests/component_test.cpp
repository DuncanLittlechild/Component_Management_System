#include "CMS/components/FuelPumpComponentData.h"
#include "CMS/components/LandingGearComponentData.h"
#include "CMS/recorders/EventMediator.h"
#include "gtest/gtest.h"

#if PRODUCTION_BUILD == 0

/////////////////////////////////
/////  COMPONENTDATA TESTS //////
/////////////////////////////////
class ComponentDataTest : public ::testing::Test
{
protected:
    LandingGear::Data landingGear{};
    FuelPump::Data fuelPump{};
};

class MockEventMediator : public EventMediator
{
public:
    std::vector<StressEventData> record{};
    int cyclesComplete{0};
    void AddStressEvent(const StressEventData& data)
    {
        record.push_back(data);
    }
    void CycleComplete()
    {
        ++cyclesComplete;
    }
};

class ComponentDataMedTest : public ComponentDataTest
{
protected:
    ComponentDataMedTest()
    {
        landingGear.SetEventMediator(&lgMediator);
        fuelPump.SetEventMediator(&fpMediator);
    }

    MockEventMediator lgMediator{};
    MockEventMediator fpMediator{};
};

TEST_F(ComponentDataTest, UC01)
{
    using namespace LandingGear;
    landingGear.SetState(Data::DOWN);
    landingGear.TryRetract();
    EXPECT_EQ(landingGear.GetState(), Data::RETRACTING);
    int loopCount {0};
    while(landingGear.GetTransitProgress() < 1.0 && loopCount++ < 50)
    {
        landingGear.Update(0.1);
    }

    EXPECT_LT(loopCount, 50);

    EXPECT_EQ(landingGear.GetState(), Data::UP);
}

TEST_F(ComponentDataTest, UC02)
{
    using namespace LandingGear;
    landingGear.SetState(Data::UP);
    landingGear.TryRetract();
    EXPECT_EQ(landingGear.GetState(), Data::UP);
}

TEST_F(ComponentDataTest, UC03)
{
    using namespace LandingGear;
    landingGear.SetState(Data::RETRACTING);
    landingGear.TryRetract();
    EXPECT_EQ(landingGear.GetState(), Data::RETRACTING);
}

TEST_F(ComponentDataTest, UC04)
{
    using namespace LandingGear;
    landingGear.SetState(Data::EXTENDING);
    landingGear.TryRetract();
    EXPECT_EQ(landingGear.GetState(), Data::EXTENDING);
}

TEST_F(ComponentDataTest, UC05)
{
    using namespace LandingGear;
    landingGear.SetState(Data::DOWN);
    landingGear.TryExtend();
    EXPECT_EQ(landingGear.GetState(), Data::DOWN);
}

TEST_F(ComponentDataTest, UC06)
{
    using namespace LandingGear;
    landingGear.SetState(Data::UP);
    landingGear.TryExtend();
    EXPECT_EQ(landingGear.GetState(), Data::EXTENDING);
    int loopCount {0};
    while(landingGear.GetTransitProgress() < 1.0 && loopCount++ < 50)
    {
        landingGear.Update(0.1);
    }

    EXPECT_LT(loopCount, 50);

    EXPECT_EQ(landingGear.GetState(), Data::DOWN);
}

TEST_F(ComponentDataTest, UC07)
{
    using namespace LandingGear;
    landingGear.SetState(Data::RETRACTING);
    landingGear.TryExtend();
    EXPECT_EQ(landingGear.GetState(), Data::RETRACTING);
}

TEST_F(ComponentDataTest, UC08)
{
    using namespace LandingGear;
    landingGear.SetState(Data::EXTENDING);
    landingGear.TryExtend();
    EXPECT_EQ(landingGear.GetState(), Data::EXTENDING);
}

TEST_F(ComponentDataTest, UC09)
{
    fuelPump.SetOn(true);
    fuelPump.Update(1.0);

    EXPECT_NEAR(fuelPump.GetOutputPressure(), 1.0, 0.01);
}

TEST_F(ComponentDataTest, UC10)
{
    fuelPump.SetOn(false);
    fuelPump.Update(1.0);

    EXPECT_NEAR(fuelPump.GetOutputPressure(), .0, 0.01);
}

TEST_F(ComponentDataTest, UC11)
{
    fuelPump.SetOn(true);
    fuelPump.Update(-1.0);

    EXPECT_NEAR(fuelPump.GetOutputPressure(), .0, 0.01);
}

TEST_F(ComponentDataMedTest, UC12)
{
    using namespace LandingGear;
    landingGear.SetState(Data::DOWN);
    landingGear.TryRetract();
    EXPECT_EQ(landingGear.GetState(), Data::RETRACTING);
    int loopCount {0};
    while(landingGear.GetTransitProgress() < 1.0 && loopCount++ < 50)
    {
        landingGear.Update(0.1);
    }

    EXPECT_LT(loopCount, 50);

    EXPECT_EQ(lgMediator.cyclesComplete, 1);
    EXPECT_EQ(lgMediator.record.size(), 1);
    EXPECT_NEAR(lgMediator.record[0].stress, 1.0, 0.01);
}

TEST_F(ComponentDataMedTest, UC13)
{
    using namespace LandingGear;
    landingGear.SetState(Data::UP);
    landingGear.TryRetract();
    EXPECT_EQ(lgMediator.cyclesComplete, 0);
    EXPECT_EQ(lgMediator.record.size(), 0);
}

TEST_F(ComponentDataMedTest, UC14)
{
    using namespace LandingGear;
    landingGear.SetState(Data::UP);
    landingGear.TryExtend();
    EXPECT_EQ(landingGear.GetState(), Data::EXTENDING);
    int loopCount {0};
    while(landingGear.GetTransitProgress() < 1.0 && loopCount++ < 50)
    {
        landingGear.Update(0.1);
    }
    EXPECT_LT(loopCount, 50);

    EXPECT_EQ(lgMediator.cyclesComplete, 1);
    EXPECT_EQ(lgMediator.record.size(), 1);
    EXPECT_NEAR(lgMediator.record[0].stress, 1.0, 0.01);
}

TEST_F(ComponentDataMedTest, UC15)
{
    fuelPump.SetOn(true);
    fuelPump.Update(1.0);

    EXPECT_EQ(fpMediator.cyclesComplete, 0);
    EXPECT_EQ(fpMediator.record.size(), 1);
    EXPECT_NEAR(fpMediator.record[0].stress, 1.0, 0.01);
}

TEST_F(ComponentDataMedTest, UC16)
{
    fuelPump.SetOn(false);
    fuelPump.Update(1.0);

    EXPECT_EQ(fpMediator.cyclesComplete, 0);
    EXPECT_EQ(fpMediator.record.size(), 0);
}

TEST_F(ComponentDataMedTest, UC17)
{
    fuelPump.SetOn(true);
    fuelPump.Update(1.0);
    fuelPump.SetOn(false);
    EXPECT_EQ(fpMediator.cyclesComplete, 1);
    EXPECT_EQ(fpMediator.record.size(), 1);
    EXPECT_NEAR(fpMediator.record[0].stress, 1.0, 0.01);
}

#endif