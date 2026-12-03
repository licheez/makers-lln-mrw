#include <gtest/gtest.h>
#include <MethodResultBase.h>

using namespace makerslln::mrw;

TEST(MethodResultBaseTests, EmptyResultIsSuccessful)
{
    MethodResultBase result;

    EXPECT_TRUE(result.success());
    EXPECT_FALSE(result.failure());
    EXPECT_EQ(SeverityEnu::Ok, result.severity());
    EXPECT_EQ(0, result.notificationCount());
    EXPECT_FALSE(result.hasOverflow());
}

TEST(MethodResultBaseTests, NotificationObjectIsStored)
{
    MethodResultBase result;

    const MethodResultNotification notification(
        SeverityEnu::Info, "Information");

    EXPECT_TRUE(result.addNotification(notification));

    ASSERT_EQ(1, result.notificationCount());
    EXPECT_EQ(SeverityEnu::Info,
              result.notifications()[0].severity());

    EXPECT_TRUE(result.success());
    EXPECT_FALSE(result.hasOverflow());
}

TEST(MethodResultBaseTests, HighestSeverityIsReturned)
{
    MethodResultBase result;

    result.addNotification(SeverityEnu::Warning, "Warning");
    result.addNotification(SeverityEnu::Debug, "Debug");
    result.addNotification(SeverityEnu::Error, "Error");
    result.addNotification(SeverityEnu::Info, "Information");

    EXPECT_EQ(SeverityEnu::Error, result.severity());
    EXPECT_TRUE(result.failure());
    EXPECT_FALSE(result.success());
}

TEST(MethodResultBaseTests, MaximumCapacityDoesNotCauseOverflow)
{
    MethodResultBase result;

    static_assert(
    MethodResultBase::MaxNotifications == 4,
    "Maximum notification capacity must be 4");

    EXPECT_TRUE(result.addNotification(SeverityEnu::Trace, "Trace"));
    EXPECT_TRUE(result.addNotification(SeverityEnu::Debug, "Debug"));
    EXPECT_TRUE(result.addNotification(SeverityEnu::Info, "Info"));
    EXPECT_TRUE(result.addNotification(SeverityEnu::Warning, "Warning"));

    EXPECT_EQ(4, result.notificationCount());
    EXPECT_FALSE(result.hasOverflow());
    EXPECT_TRUE(result.success());
}

TEST(MethodResultBaseTests, HigherSeverityReplacesLowestNotification)
{
    MethodResultBase result;

    result.addNotification(SeverityEnu::Info, "Info");
    result.addNotification(SeverityEnu::Trace, "Trace");
    result.addNotification(SeverityEnu::Debug, "Debug");
    result.addNotification(SeverityEnu::Warning, "Warning");

    EXPECT_TRUE(
        result.addNotification(SeverityEnu::Fatal, "Fatal"));

    ASSERT_EQ(4, result.notificationCount());
    EXPECT_TRUE(result.hasOverflow());

    EXPECT_EQ(SeverityEnu::Info, result.notifications()[0].severity());
    EXPECT_EQ(SeverityEnu::Fatal, result.notifications()[1].severity());
    EXPECT_EQ(SeverityEnu::Debug, result.notifications()[2].severity());
    EXPECT_EQ(SeverityEnu::Warning, result.notifications()[3].severity());

    EXPECT_EQ(SeverityEnu::Fatal, result.severity());
    EXPECT_TRUE(result.failure());
}

TEST(MethodResultBaseTests, LowerSeverityIsRejected)
{
    MethodResultBase result;

    result.addNotification(SeverityEnu::Info, "Info");
    result.addNotification(SeverityEnu::Warning, "Warning");
    result.addNotification(SeverityEnu::Error, "Error");
    result.addNotification(SeverityEnu::Fatal, "Fatal");

    EXPECT_FALSE(
        result.addNotification(SeverityEnu::Trace, "Trace"));

    ASSERT_EQ(4, result.notificationCount());
    EXPECT_TRUE(result.hasOverflow());
    EXPECT_EQ(SeverityEnu::Info, result.notifications()[0].severity());
    EXPECT_EQ(SeverityEnu::Fatal, result.severity());
}

TEST(MethodResultBaseTests, EqualSeverityIsRejected)
{
    MethodResultBase result;

    result.addNotification(SeverityEnu::Info, "Info");
    result.addNotification(SeverityEnu::Warning, "Warning");
    result.addNotification(SeverityEnu::Error, "Error");
    result.addNotification(SeverityEnu::Fatal, "Fatal");

    EXPECT_FALSE(
        result.addNotification(SeverityEnu::Info, "Another info"));

    EXPECT_EQ(4, result.notificationCount());
    EXPECT_TRUE(result.hasOverflow());
}

TEST(MethodResultBaseTests, FirstLowestSeverityIsReplaced)
{
    MethodResultBase result;

    result.addNotification(SeverityEnu::Trace, "First trace");
    result.addNotification(SeverityEnu::Trace, "Second trace");
    result.addNotification(SeverityEnu::Info, "Info");
    result.addNotification(SeverityEnu::Warning, "Warning");

    EXPECT_TRUE(
        result.addNotification(SeverityEnu::Error, "Error"));

    ASSERT_EQ(4, result.notificationCount());
    EXPECT_TRUE(result.hasOverflow());
    EXPECT_EQ(SeverityEnu::Error, result.notifications()[0].severity());
    EXPECT_EQ(SeverityEnu::Trace, result.notifications()[1].severity());
}