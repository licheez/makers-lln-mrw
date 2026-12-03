#include <gtest/gtest.h>
#include <SeverityEnu.h>

using namespace makerslln::mrw;

TEST(SeverityEnuTests, NumericValuesAreCorrect)
{
    EXPECT_EQ(0, static_cast<uint8_t>(SeverityEnu::Ok));
    EXPECT_EQ(1, static_cast<uint8_t>(SeverityEnu::Trace));
    EXPECT_EQ(2, static_cast<uint8_t>(SeverityEnu::Debug));
    EXPECT_EQ(3, static_cast<uint8_t>(SeverityEnu::Info));
    EXPECT_EQ(4, static_cast<uint8_t>(SeverityEnu::Warning));
    EXPECT_EQ(5, static_cast<uint8_t>(SeverityEnu::Error));
    EXPECT_EQ(6, static_cast<uint8_t>(SeverityEnu::Fatal));
}

TEST(SeverityEnuTests, FailureClassificationIsCorrect)
{
    EXPECT_FALSE(isFailure(SeverityEnu::Ok));
    EXPECT_FALSE(isFailure(SeverityEnu::Trace));
    EXPECT_FALSE(isFailure(SeverityEnu::Debug));
    EXPECT_FALSE(isFailure(SeverityEnu::Info));
    EXPECT_FALSE(isFailure(SeverityEnu::Warning));

    EXPECT_TRUE(isFailure(SeverityEnu::Error));
    EXPECT_TRUE(isFailure(SeverityEnu::Fatal));
}

TEST(SeverityEnuTests, CharacterConversionIsCorrect)
{
    EXPECT_EQ('O', toChar(SeverityEnu::Ok));
    EXPECT_EQ('T', toChar(SeverityEnu::Trace));
    EXPECT_EQ('D', toChar(SeverityEnu::Debug));
    EXPECT_EQ('I', toChar(SeverityEnu::Info));
    EXPECT_EQ('W', toChar(SeverityEnu::Warning));
    EXPECT_EQ('E', toChar(SeverityEnu::Error));
    EXPECT_EQ('F', toChar(SeverityEnu::Fatal));
}

TEST(SeverityEnuTests, UnknownSeverityReturnsQuestionMark)
{
    // Arrange
    constexpr auto severity = static_cast<SeverityEnu>(255);

    // Act
    const auto result = toChar(severity);

    // Assert
    EXPECT_EQ('?', result);
}