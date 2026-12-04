#include <MakersLlnMrw.h>

using namespace makerslln::mrw;

// Performs a safe integer division.
static MethodResult<int> divide(const int dividend, const int divisor)
{
    MethodResult<int> result;

    if (divisor == 0)
    {
        result.addNotification(
            SeverityEnu::Error,
            "Division by zero");

        return result;
    }

    result.setData(dividend / divisor);

    if (dividend % divisor != 0)
    {
        result.addNotification(
            SeverityEnu::Warning,
            "Integer division truncated the result");
    }
    else
    {
        result.addNotification(
            SeverityEnu::Info,
            "Division completed successfully");
    }

    return result;
}

// Displays a method result in the serial monitor.
void printResult(const MethodResult<int>& result)
{
    Serial.print("Success: ");
    Serial.println(result.success() ? "true" : "false");

    Serial.print("Severity: ");
    Serial.println(toChar(result.severity()));

    if (result.hasData())
    {
        Serial.print("Data: ");
        Serial.println(result.data());
    }

    for (uint8_t i = 0; i < result.notificationCount(); ++i)
    {
        const auto& notification = result.notifications()[i];

        Serial.print("[");
        Serial.print(toChar(notification.severity()));
        Serial.print("] ");
        Serial.println(notification.message());
    }

    Serial.println();
}

void setup()
{
    Serial.begin(9600);

    Serial.println("MakersLLN MRW - Basic Execution");
    Serial.println();

    Serial.println("Example 1: divide(10, 2)");
    printResult(divide(10, 2));

    Serial.println("Example 2: divide(10, 3)");
    printResult(divide(10, 3));

    Serial.println("Example 3: divide(10, 0)");
    printResult(divide(10, 0));
}

void loop()
{
    // Nothing to do.
}
