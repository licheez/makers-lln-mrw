#include <gtest/gtest.h>
#include <MethodResultNotification.h>

using namespace makerslln::mrw;

TEST(MethodResultNotificationTests, DefaultNotificationIsOk)
{
    // Arrange & Act
    MethodResultNotification notification;

    // Assert
    EXPECT_EQ(SeverityEnu::Ok, notification.severity());
    EXPECT_STREQ("", notification.message());
}

TEST(MethodResultNotificationTests, ConstructorStoresSeverityAndMessage)
{
    // Arrange & Act
    const MethodResultNotification notification(
        SeverityEnu::Warning, "Warning message");

    // Assert
    EXPECT_EQ(SeverityEnu::Warning, notification.severity());
    EXPECT_STREQ("Warning message", notification.message());
}

TEST(MethodResultNotificationTests, EmptyMessageIsAccepted)
{
    // Arrange & Act
    const MethodResultNotification notification(
        SeverityEnu::Info, "");

    // Assert
    EXPECT_EQ(SeverityEnu::Info, notification.severity());
    EXPECT_STREQ("", notification.message());
}

TEST(MethodResultNotificationTests, NullMessageBecomesEmpty)
{
    // Arrange & Act
    const MethodResultNotification notification(
        SeverityEnu::Error, nullptr);

    // Assert
    EXPECT_EQ(SeverityEnu::Error, notification.severity());
    EXPECT_STREQ("", notification.message());
}