#include <gtest/gtest.h>
#include <MakersLlnMrw.h>

using namespace makerslln::mrw;

TEST(MethodResultTests, EmptyResultIsSuccessful)
{
    // Arrange
    MethodResult<void> result;

    // Assert
    EXPECT_TRUE(result.success());
    EXPECT_FALSE(result.failure());
    EXPECT_EQ(SeverityEnu::Ok, result.severity());
    EXPECT_EQ(0, result.notificationCount());
    EXPECT_FALSE(result.hasOverflow());
}

TEST(MethodResultTests, DefaultResultHasNoData)
{
    // Arrange
    MethodResult<int> result;

    // Assert
    EXPECT_FALSE(result.hasData());
    EXPECT_TRUE(result.success());
}

TEST(MethodResultTests, ConstructorStoresData)
{
    // Arrange
    const MethodResult<int> result(42);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(42, result.data());
    EXPECT_TRUE(result.success());
}

TEST(MethodResultTests, SetDataStoresData)
{
    // Arrange
    MethodResult<int> result;

    // Act
    result.setData(42);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(42, result.data());
}

TEST(MethodResultTests, SetDataReplacesExistingData)
{
    // Arrange
    MethodResult<int> result(42);

    // Act
    result.setData(100);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(100, result.data());
}

TEST(MethodResultTests, ZeroIsValidData)
{
    // Arrange
    const MethodResult<int> result(0);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(0, result.data());
}

TEST(MethodResultTests, FailureDoesNotRemoveData)
{
    // Arrange
    MethodResult<int> result(42);

    // Act
    result.addNotification(
        SeverityEnu::Error, "Operation failed");

    // Assert
    EXPECT_TRUE(result.failure());
    EXPECT_FALSE(result.success());
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(42, result.data());
}

TEST(MethodResultTests, SetDataDoesNotClearFailure)
{
    // Arrange
    MethodResult<int> result;

    result.addNotification(
        SeverityEnu::Error, "Operation failed");

    // Act
    result.setData(42);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(42, result.data());
    EXPECT_TRUE(result.failure());
    EXPECT_EQ(1, result.notificationCount());
}

TEST(MethodResultTests, CustomDataTypeIsSupported)
{
    // Arrange
    struct Coordinates
    {
        int x;
        int y;
    };

    const Coordinates coordinates{10, 20};

    // Act
    const MethodResult<Coordinates> result(coordinates);

    // Assert
    EXPECT_TRUE(result.hasData());
    EXPECT_EQ(10, result.data().x);
    EXPECT_EQ(20, result.data().y);
}