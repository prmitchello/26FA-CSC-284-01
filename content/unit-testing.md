# Unit Testing in C++: A Practical Introduction

## 1. Introduction: How Do We Know Our Code Works?

Imagine that you have written a function that calculates the average of a collection of numbers.

```cpp
double calculateAverage(const std::vector<int>& numbers) {
    int total = 0;

    for (int number : numbers) {
        total += number;
    }

    return static_cast<double>(total) / numbers.size();
}
```

You try it with the following input:

```cpp
std::vector<int> numbers{10, 20, 30};

std::cout << calculateAverage(numbers);
```

The output is:

```text
20
```

It works!

But does it really?

What happens if:
- The vector is empty?
- The vector contains one element?
- All the numbers are negative?
- The numbers are very large?
- The function is called with different combinations of values?

Testing a program by running it manually and looking at its output is useful, but it has limitations.

You might test a function today, make changes to it tomorrow, and accidentally break something that previously worked.

How would you know?

This is where **unit testing** becomes useful.

### What is unit testing?

Unit testing is the practice of testing individual pieces of software independently to verify that they behave as expected.

A unit is typically a small, independently testable piece of code, such as:

- A function
- A class method
- A class
- A small component of an application

A unit test provides an input, executes the code, and checks whether the actual result matches the expected result.

The basic idea is:

```text
Arrange → Act → Assert
```

1. Arrange: Set up the data needed for the test.
2. Act: Execute the function or method being tested.
3. Assert: Verify that the result is what we expected.

### Exercise 1: Identify What Needs Testing

Consider a function that converts Fahrenheit to Celsius.

```cpp
double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}
```

Answer the following questions:

1. What is the unit being tested?
2. What input would you use to test whether the function works?
3. What should the function return when given 32 degrees Fahrenheit?
4. What other inputs would help you determine whether the function works correctly?
5. Why might testing only one input be insufficient?

---

## 2. Why Automated Testing?

Let's compare two approaches.

### Approach A: Manual testing

You write a program that calls your function:

```cpp
int main() {
    std::cout << fahrenheitToCelsius(32) << '\n';
    std::cout << fahrenheitToCelsius(212) << '\n';
    std::cout << fahrenheitToCelsius(68) << '\n';
}
```

You examine the output and decide whether the results are correct.

This is fine for a small experiment.

However, imagine having 50 functions and hundreds of test cases.

You would need to:
- Run the application.
- Provide the appropriate inputs.
- Examine the output.
- Decide whether each result is correct.
- Repeat the process every time the code changes.

This becomes tedious and error-prone.

### Approach B: Automated testing

Instead of manually examining output, we write code that checks the results for us.

Conceptually:

```cpp
assert(fahrenheitToCelsius(32) == 0.0);
assert(fahrenheitToCelsius(212) == 100.0);
assert(fahrenheitToCelsius(68) == 20.0);
```

If an assertion fails, the program reports a problem.

This is the foundation of automated testing.

### Exercise 2: Write Your First Assertions

Consider this function:

```cpp
bool isEven(int number) {
    return number % 2 == 0;
}
```

Write three assertions that verify:

1. The function returns `true` for an even positive number.
2. The function returns `false` for an odd positive number.
3. The function returns `true` for zero.

Try compiling and running your program.

What happens if you intentionally change the function to:

```cpp
return number % 2 == 1;
```

What does the failed assertion tell you?

---

## 3. Introducing GoogleTest

C++ provides a standard `assert()` macro, but professional software projects often use a testing framework.

A testing framework provides functionality for:

- Organizing tests.
- Comparing actual and expected values.
- Reporting failures.
- Running individual tests.
- Running entire test suites.
- Producing useful test reports.

One popular C++ testing framework is **GoogleTest**, also known as gtest.

GoogleTest is an open-source testing framework maintained by Google.

It provides macros such as:

| Macro | Purpose |
|---|---|
| `TEST()` | Defines a test case |
| `EXPECT_EQ()` | Checks whether two values are equal |
| `EXPECT_NE()` | Checks whether two values are not equal |
| `EXPECT_TRUE()` | Checks whether a condition is true |
| `EXPECT_FALSE()` | Checks whether a condition is false |
| `EXPECT_GT()` | Checks whether one value is greater than another |
| `EXPECT_LT()` | Checks whether one value is less than another |
| `ASSERT_EQ()` | Checks equality and stops the current test if it fails |
| `ASSERT_TRUE()` | Checks a condition and stops the current test if it fails |

We will use GoogleTest throughout this lecture.

### Setting up GoogleTest

There are several ways to install GoogleTest. For this course, we will use CMake and FetchContent so that CMake can download the dependency when configuring the project.

### Installing CMake

CMake is a cross-platform build system used to configure and build C++ projects. We will use CMake in CSC-284 to manage project builds and external libraries, including GoogleTest.

These instructions cover Windows and macOS.

### 1. Windows Installation

The easiest way to install CMake on Windows is through the official installer.

Step 1: Download CMake

1. Visit the official CMake download page: [CMake Downloads](https://cmake.org/download/).
2. Find the latest stable release.
3. Under Windows, download the **Windows x64 Installer (.msi)**.

Step 2: Run the installer

1. Open the downloaded installer.
2. Follow the installation instructions.
3. When prompted about adding CMake to the system PATH, select:

   **Add CMake to the system PATH for all users**

   Alternatively, select the option for the current user if you don't have administrator privileges.
4. Complete the installation.

Step 3: Verify the installation

Open a new Command Prompt or PowerShell window and execute:

```
cmake --version
```

You should see output similar to:

```
cmake version 4.x.x

CMake suite maintained and supported by Kitware.
```

The exact version will depend on the release you installed.

If Windows reports that `cmake` is not recognized, close and reopen the terminal. If that doesn't help, check that CMake was added to PATH.

### 2. macOS Installation

There are two common ways to install CMake on macOS.

### Option A: Using Homebrew (Recommended)

If you already have Homebrew installed, this is the easiest approach.

Step 1: Open Terminal

Step 2: Install CMake

```
brew install cmake
```

Step 3: Verify the installation*
```
cmake --version
```

You should see output similar to:

```
cmake version 4.x.x
```

### Option B: Using the official installer

If you don't have Homebrew installed:

1. Visit [CMake Downloads](https://cmake.org/download/).
2. Download the macOS universal `.dmg` installer.
3. Open the downloaded file.
4. Follow the installation instructions.
5. Open a new Terminal window.
6. Run:

```
cmake --version
```

If the command isn't found, check the installation instructions included with the downloaded package and ensure the CMake executable is available through your PATH.

### Sync Instuctor Updates
Click on the VCR Extension button, then Sync instructor updates

### Building the project

On the terminal in VS Code, cd to `exercises/unit_testing` from your `26FA-CSC-284-01` folder.

Then run
```bash
cmake -S . -B build
cmake --build build
```

Run the tests:

```bash
ctest --test-dir build --output-on-failure
```

We have not written any tests yet, so the test suite will initially contain zero tests.

Our next step is to write one.

---

## 4. Writing Your First GoogleTest Test

Let's test our temperature conversion function.

Add the following to `tests/TemperatureTests.cpp`:

```cpp
#include <gtest/gtest.h>

#include "Temperature.h"

TEST(TemperatureTests, FreezingPoint) {
    double result = fahrenheitToCelsius(32.0);

    EXPECT_EQ(result, 0.0);
}
```

Let's break this down.

### TEST()

```cpp
TEST(TemperatureTests, FreezingPoint)
```

The `TEST()` macro defines a test.

It accepts two arguments:

1. Test suite name: `TemperatureTests`
2. Test name: `FreezingPoint`

Together, these identify the test.

Test names should describe what is being tested.

For example:

```cpp
TEST(TemperatureTests, BoilingPoint)
TEST(TemperatureTests, RoomTemperature)
TEST(TemperatureTests, NegativeTemperature)
```

### EXPECT_EQ()

```cpp
EXPECT_EQ(result, 0.0);
```

This checks whether the actual result is equal to the expected result.

If the values are different, GoogleTest reports a failure.

Notice that we don't need to write a `main()` function. We link against `GTest::gtest_main`, which supplies the test runner.

Rebuild:

```bash
cmake --build build
```

Run:

```bash
ctest --test-dir build --output-on-failure
```

You should see the test pass.

### Exercise 3: Write More Tests

Add the following tests to `TemperatureTests.cpp`:

1. Test the boiling point of water: 212°F should convert to 100°C.
2. Test room temperature: 68°F should convert to 20°C.
3. Test a negative temperature: -40°F should convert to -40°C.

For each test:
- Use a descriptive test name.
- Call `fahrenheitToCelsius()`.
- Use an appropriate GoogleTest assertion.

Run the entire test suite.

How many tests should pass?

---

## 5. Testing Multiple Conditions

A function should generally be tested with multiple inputs.

Consider the following function:

```cpp
bool isEven(int number) {
    return number % 2 == 0;
}
```

There are several possible inputs:

| Input | Expected result |
|---:|---|
| 2 | true |
| 3 | false |
| 0 | true |
| -4 | true |
| -7 | false |

We could create a separate test for every input.

```cpp
TEST(NumberTests, PositiveEvenNumber) {
    EXPECT_TRUE(isEven(2));
}

TEST(NumberTests, PositiveOddNumber) {
    EXPECT_FALSE(isEven(3));
}

TEST(NumberTests, ZeroIsEven) {
    EXPECT_TRUE(isEven(0));
}
```

This works.

However, GoogleTest also provides a way to test multiple values in one test using a loop.

```cpp
TEST(NumberTests, EvenNumbers) {
    std::vector<int> values{2, 4, 6, 8, 10};

    for (int value : values) {
        EXPECT_TRUE(isEven(value));
    }
}
```

You will need to include `<vector>`.

The test checks all the values in the collection.

An important distinction:

- Multiple assertions can exist in one test.
- A failed `EXPECT_*` assertion does not prevent subsequent assertions from executing.
- A failed `ASSERT_*` assertion immediately stops the current test.

### EXPECT_* versus ASSERT_*

Consider:

```cpp
TEST(NumberTests, Example) {
    EXPECT_EQ(2 + 2, 5);
    EXPECT_EQ(3 + 3, 6);
}
```

The first assertion fails, but the second assertion still executes.

Now consider:

```cpp
TEST(NumberTests, Example) {
    ASSERT_EQ(2 + 2, 5);
    EXPECT_EQ(3 + 3, 6);
}
```

The first assertion fails, so execution stops immediately.

Use `EXPECT_*` when it makes sense to continue checking other conditions.

Use `ASSERT_*` when continuing would be meaningless or unsafe.

### Exercise 4: EXPECT versus ASSERT

Consider a function that returns a pointer:

```cpp
int* findValue(std::vector<int>& values, int target);
```

Assume that it returns a pointer to the matching element or `nullptr` if the value is not found.

Write a test that:

1. Creates a vector containing `{10, 20, 30}`.
2. Calls `findValue()` looking for 20.
3. Checks that the returned pointer is not null.
4. Checks that the pointed-to value is 20.

Why is `ASSERT_NE(pointer, nullptr)` more appropriate than `EXPECT_NE(pointer, nullptr)` before dereferencing the pointer?

---

## 6. Testing Boundary Conditions and Edge Cases

One of the most important skills in software testing is identifying situations that might cause a program to behave unexpectedly.

Developers naturally tend to test normal inputs.

For example, if a function accepts a number between 1 and 100, a developer might test:

- 25
- 50
- 75

But what about:

- 0
- 1
- 100
- 101
- Negative numbers

These are examples of boundary conditions.

A boundary condition occurs at or near the limits of acceptable input.

An edge case is an unusual or exceptional situation that might reveal a problem.

Let's examine a function that divides two numbers.

```cpp
double divide(double numerator, double denominator) {
    return numerator / denominator;
}
```

What happens if the denominator is zero?

Depending on the types and environment, floating-point division by zero can produce infinity or NaN rather than throwing an exception.

Let's improve the function:

```cpp
double divide(double numerator, double denominator) {
    if (denominator == 0.0) {
        throw std::invalid_argument("Division by zero");
    }

    return numerator / denominator;
}
```

Now we can test both normal behavior and exceptional behavior.

### Testing normal behavior

```cpp
TEST(MathTests, Division) {
    EXPECT_EQ(divide(10.0, 2.0), 5.0);
}
```

### Testing exceptional behavior

GoogleTest provides `EXPECT_THROW()`:

```cpp
TEST(MathTests, DivisionByZero) {
    EXPECT_THROW(
        divide(10.0, 0.0),
        std::invalid_argument
    );
}
```

This verifies that the function throws the expected exception.

Other useful exception assertions include:

```cpp
EXPECT_NO_THROW(functionCall());
EXPECT_ANY_THROW(functionCall());
```

### Exercise 5: Boundary Conditions

Consider this function:

```cpp
int calculateDiscount(int age) {
    if (age < 0) {
        throw std::invalid_argument("Age cannot be negative");
    }

    if (age >= 65) {
        return 20;
    }

    return 0;
}
```

The function returns a discount percentage based on age.

Write tests for:

1. A person who is 30 years old.
2. A person who is exactly 65 years old.
3. A person who is 64 years old.
4. A person who is 100 years old.
5. A person whose age is -1.

For each test, determine whether you should use `EXPECT_EQ()` or `EXPECT_THROW()`.

Think about why testing age 64 and age 65 is particularly important.

---

## 7. Testing Classes and Objects

So far, we have tested standalone functions.

However, C++ applications frequently use classes to encapsulate data and behavior.

Let's create a simple `BankAccount` class.

`BankAccount.h`:

```cpp
#pragma once

class BankAccount {
private:
    double balance;

public:
    explicit BankAccount(double initialBalance);

    void deposit(double amount);
    void withdraw(double amount);

    double getBalance() const;
};
```

`BankAccount.cpp`:

```cpp
#include "BankAccount.h"

#include <stdexcept>

BankAccount::BankAccount(double initialBalance)
    : balance(initialBalance) {

    if (initialBalance < 0) {
        throw std::invalid_argument("Invalid initial balance");
    }
}

void BankAccount::deposit(double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Deposit must be positive");
    }

    balance += amount;
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Withdrawal must be positive");
    }

    if (amount > balance) {
        throw std::runtime_error("Insufficient funds");
    }

    balance -= amount;
}

double BankAccount::getBalance() const {
    return balance;
}
```

We want to test the behavior of this class.

Create `BankAccountTests.cpp`:

```cpp
#include <gtest/gtest.h>

#include "BankAccount.h"

TEST(BankAccountTests, InitialBalance) {
    BankAccount account(100.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}
```

Notice the use of:

```cpp
EXPECT_DOUBLE_EQ()
```

Floating-point values can have precision limitations.

GoogleTest provides specialized assertions for floating-point comparisons.

Other useful assertions include:

```cpp
EXPECT_FLOAT_EQ(actual, expected);
EXPECT_NEAR(actual, expected, tolerance);
```

For example:

```cpp
EXPECT_NEAR(0.333333, 1.0 / 3.0, 0.00001);
```

This checks whether two values are within an acceptable tolerance.

### Testing object behavior

A class should be tested not only for its initial state but also for how its state changes.

```cpp
TEST(BankAccountTests, Deposit) {
    BankAccount account(100.0);

    account.deposit(50.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 150.0);
}
```

This test:
1. Creates an account.
2. Deposits money.
3. Checks the resulting balance.

We can also test withdrawals:

```cpp
TEST(BankAccountTests, Withdrawal) {
    BankAccount account(100.0);

    account.withdraw(30.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 70.0);
}
```

And invalid operations:

```cpp
TEST(BankAccountTests, CannotWithdrawMoreThanBalance) {
    BankAccount account(100.0);

    EXPECT_THROW(
        account.withdraw(200.0),
        std::runtime_error
    );

    EXPECT_DOUBLE_EQ(account.getBalance(), 100.0);
}
```

Notice that we also verify the balance after the failed withdrawal.

This is important: a failed operation should not accidentally modify the object's state.

### Exercise 6: Test the BankAccount Class

Write tests for the following scenarios:

1. Creating an account with a negative initial balance.
2. Depositing zero dollars.
3. Depositing a negative amount.
4. Withdrawing zero dollars.
5. Withdrawing a negative amount.
6. Withdrawing the entire balance.
7. Verifying that a failed withdrawal does not change the balance.

Try to think of additional situations that could expose bugs.

---

## 8. Test Fixtures: Avoiding Repeated Setup Code

As test suites become larger, you will notice that many tests require similar setup.

Consider our bank account tests.

Several tests create an account with an initial balance of $100.

```cpp
TEST(BankAccountTests, Deposit) {
    BankAccount account(100.0);

    account.deposit(50.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 150.0);
}

TEST(BankAccountTests, Withdrawal) {
    BankAccount account(100.0);

    account.withdraw(30.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 70.0);
}
```

We repeat the same setup code.

GoogleTest provides **test fixtures** to solve this problem.

A test fixture is a class that provides shared setup and teardown functionality for related tests.

Create a fixture:

```cpp
class BankAccountFixture : public ::testing::Test {
protected:
    BankAccount account{100.0};
};
```

The `protected` member is accessible to the fixture's tests.

We can now use `TEST_F()` instead of `TEST()`.

```cpp
TEST_F(BankAccountFixture, Deposit) {
    account.deposit(50.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 150.0);
}

TEST_F(BankAccountFixture, Withdrawal) {
    account.withdraw(30.0);

    EXPECT_DOUBLE_EQ(account.getBalance(), 70.0);
}
```

Each test gets its own fresh fixture instance.

This is important because one test should not affect another test.

### SetUp() and TearDown()

GoogleTest also provides methods that run before and after each test.

```cpp
class BankAccountFixture : public ::testing::Test {
protected:
    BankAccount account{100.0};

    void SetUp() override {
        // Runs before each test.
    }

    void TearDown() override {
        // Runs after each test.
    }
};
```

Common uses include:
- Initializing test data.
- Opening temporary files.
- Creating database connections.
- Setting up objects required by multiple tests.
- Cleaning up external resources.

### Exercise 7: Create a Test Fixture

Create a test fixture for a `ShoppingCart` class.

Assume the class provides:

```cpp
class ShoppingCart {
public:
    void addItem(const std::string& item, double price);
    void removeItem(const std::string& item);
    double getTotal() const;
    int getItemCount() const;
};
```

Your fixture should:
1. Create a shopping cart before each test.
2. Add two products during setup.
3. Test the total price.
4. Test the number of items.
5. Test removing an item.

Why should each test start with a fresh shopping cart?

---

## 9. Testing Collections of Inputs: Parameterized Tests

Sometimes we want to execute the same test logic with many different input values.

For example, consider testing:

```cpp
bool isEven(int number);
```

We want to test several values without writing a separate test function for each one.

GoogleTest supports parameterized tests.

Example:

```cpp
#include <gtest/gtest.h>

#include <tuple>

class EvenNumberTest
    : public ::testing::TestWithParam<std::pair<int, bool>> {
};

TEST_P(EvenNumberTest, ChecksWhetherNumberIsEven) {
    auto [number, expected] = GetParam();

    EXPECT_EQ(isEven(number), expected);
}

INSTANTIATE_TEST_SUITE_P(
    EvenNumberCases,
    EvenNumberTest,
    ::testing::Values(
        std::pair{2, true},
        std::pair{3, false},
        std::pair{0, true},
        std::pair{-4, true},
        std::pair{-7, false}
    )
);
```

Let's examine what happens.

`TestWithParam` defines the type of data supplied to the test.

In this example, each test receives:

```cpp
std::pair<int, bool>
```

The first value is the number being tested.

The second value is the expected result.

`GetParam()` retrieves the current test input.

`INSTANTIATE_TEST_SUITE_P()` supplies the different test cases.

GoogleTest executes the test separately for each supplied pair.

### Exercise 8: Parameterized Tests

Write a parameterized test for the following function:

```cpp
int absoluteValue(int number);
```

Test these inputs:

| Input | Expected result |
|---:|---:|
| 5 | 5 |
| -5 | 5 |
| 0 | 0 |
| -100 | 100 |
| 100 | 100 |

Your test should use:
- `TestWithParam`
- `TEST_P`
- `GetParam`
- `INSTANTIATE_TEST_SUITE_P`

How many individual test cases will GoogleTest execute?

---

## 10. What Should We Test?

A common misconception is that testing means writing a test for every line of code.

That is not the goal.

The goal is to verify that the software behaves correctly under relevant conditions.

Consider a function that calculates a shipping charge:

```cpp
double calculateShipping(double orderTotal) {
    if (orderTotal >= 100.0) {
        return 0.0;
    }

    return 9.99;
}
```

We should consider several categories of test cases.

### Normal cases

Inputs that represent ordinary usage.

```text
Order total: 50.00
Expected shipping: 9.99
```

### Boundary cases

Inputs at the limits of a condition.

```text
Order total: 99.99
Expected shipping: 9.99

Order total: 100.00
Expected shipping: 0.00
```

### Invalid cases

Inputs that should not be accepted.

Should a negative order total be allowed?

The current implementation allows it.

Perhaps that is a bug.

### Unusual cases

Inputs that may be uncommon but are still possible.

```text
Order total: 0.00
Expected shipping: 9.99
```

The expected result depends on the application's requirements.

Testing cannot determine what the correct behavior should be if the requirements are unclear.

This is why understanding requirements is just as important as writing tests.

### Exercise 9: Design a Test Plan

Consider the following function:

```cpp
double calculateShipping(double orderTotal) {
    if (orderTotal >= 100.0) {
        return 0.0;
    }

    return 9.99;
}
```

Create a test plan containing at least six test cases.

Include:
- Normal inputs.
- Boundary inputs.
- Invalid inputs.
- Unusual inputs.

For each test, specify:
1. Input.
2. Expected result.
3. Reason for including the test.

Then implement the tests using GoogleTest.

If you decide that negative order totals should be rejected, modify the function and add an appropriate exception test.

---

## 11. Code Coverage

How do we know whether our tests are exercising enough of our code?

One useful measurement is code coverage.

Code coverage measures which parts of a program were executed while running a test suite.

For example:

```cpp
int classifyNumber(int number) {
    if (number > 0) {
        return 1;
    }

    if (number < 0) {
        return -1;
    }

    return 0;
}
```

Suppose our only test is:

```cpp
TEST(NumberTests, PositiveNumber) {
    EXPECT_EQ(classifyNumber(10), 1);
}
```

We have tested the positive-number branch.

But we haven't tested:
- Negative numbers.
- Zero.

Our test suite does not exercise all the possible branches.

### Types of coverage

**Line coverage**

Measures how many executable lines were executed.

**Branch coverage**

Measures whether different decision outcomes were executed.

**Function coverage**

Measures how many functions were called.

A program can have 100% line coverage and still contain bugs.

For example, executing a line does not necessarily mean that every possible input was tested.

Coverage is a useful measurement, but it is not proof that software is correct.

### Measuring coverage with GCC

If you are using GCC, you can compile with:

```bash
g++ --coverage ...
```

With CMake, you can add the appropriate compiler and linker flags to a build configuration.

For example, for GCC:

```cmake
target_compile_options(temperature PRIVATE --coverage)
target_link_options(temperature PRIVATE --coverage)
```

You should also apply the coverage flags to the test executable.

Run the tests and generate a report using `gcov` or `gcovr`.

Coverage tooling and commands vary by compiler and operating system.

### Exercise 10: Improve Code Coverage

Use the `classifyNumber()` function.

Write tests for:
1. A positive number.
2. A negative number.
3. Zero.

Determine which branches are exercised by each test.

What happens to branch coverage when you remove the zero test?

---

## 12. Test-Driven Development (TDD)

So far, we have followed this workflow:

```text
Write code → Write tests → Run tests
```

There is another approach called **Test-Driven Development**, or TDD.

With TDD, we write tests before implementing the functionality.

The development process follows three steps:

```text
RED → GREEN → REFACTOR
```

### RED: Write a failing test

Suppose we want to implement a function:

```cpp
int multiply(int a, int b);
```

First, write a test:

```cpp
TEST(MathTests, Multiplication) {
    EXPECT_EQ(multiply(3, 4), 12);
}
```

At this point, the function might not exist yet.

The code will not compile.

Alternatively, we can provide a temporary implementation that returns zero.

The test will compile but fail.

This is the RED stage.

### GREEN: Make the test pass

Now implement the simplest functionality that makes the test pass:

```cpp
int multiply(int a, int b) {
    return a * b;
}
```

Run the test again.

It should pass.

This is the GREEN stage.

### REFACTOR: Improve the implementation

Once the test passes, improve the code without changing its behavior.

For example:
- Improve variable names.
- Remove duplication.
- Simplify logic.
- Improve organization.

Run the tests again to make sure the changes haven't broken anything.

This is the REFACTOR stage.

### Why use TDD?

TDD encourages developers to:

- Think about requirements before implementation.
- Consider how code will be used.
- Write smaller, testable functions.
- Detect problems early.
- Avoid introducing unnecessary functionality.

TDD does not guarantee bug-free software, but it can improve design and reduce the time spent debugging.

### Exercise 11: Practice TDD

Implement the following function using the RED-GREEN-REFACTOR process:

```cpp
bool isPalindrome(const std::string& text);
```

A palindrome reads the same forward and backward.

Examples:

```text
"level" → true
"radar" → true
"hello" → false
"computer" → false
```

Your requirements:

1. Start by writing tests.
2. Write the simplest implementation that makes the tests pass.
3. Add tests for empty strings and one-character strings.
4. Refactor your implementation.
5. Run all tests again.

Optional extension: Make the comparison case-insensitive.

---

## 13. Unit Testing and Larger Applications

Unit testing becomes especially valuable as applications grow.

Consider the multi-client chat server that we have been developing.

The application contains components such as:

- Client
- Server
- User
- Room
- Message
- Network communication
- Thread management

How could we test these components?

Not every test needs to start an actual server or connect to another computer.

For example, we could test a message formatting function independently:

```cpp
std::string formatMessage(
    const std::string& username,
    const std::string& message
);
```

We could test room-management logic independently:

```cpp
class Room {
public:
    void addUser(const std::string& username);
    void removeUser(const std::string& username);
    bool hasUser(const std::string& username) const;
};
```

We could test:
- Adding a user.
- Removing a user.
- Adding the same user twice.
- Removing a nonexistent user.
- Checking whether a user exists.

However, testing actual socket communication or multithreaded behavior is more complicated.

This is where other testing techniques become useful:

- Unit testing: Test individual components.
- Integration testing: Test how components work together.
- System testing: Test the complete application.
- Stress testing: Test behavior under heavy workloads.

We will primarily focus on unit testing in this lecture.

### Exercise 12: Unit Testing the Chatroom

Consider the `Room` class described above.

Write a test suite that verifies:

1. A newly created room contains no users.
2. Adding a user increases the number of users.
3. Adding two different users works correctly.
4. Adding the same user twice does not create a duplicate.
5. Removing a user works correctly.
6. Removing a nonexistent user does not cause a crash.
7. `hasUser()` returns the correct result.

Assume you can add a `getUserCount()` method to the class.

Think about which tests can be performed without running a network server.

---

## 14. Running Tests Automatically

In a real software development environment, developers should not have to remember to run tests manually every time they change code.

Build systems and continuous integration tools can automate this process.

For example, GitHub Actions can:

1. Check out the source code.
2. Install or configure the compiler and CMake.
3. Configure the project.
4. Build the application.
5. Run the unit tests.
6. Report whether the tests passed or failed.

A simplified workflow might look like this:

```yaml
name: C++ Tests

on:
  push:
  pull_request:

jobs:
  test:
    runs-on: ubuntu-latest

    steps:
      - name: Checkout source
        uses: actions/checkout@v4

      - name: Configure
        run: cmake -S . -B build

      - name: Build
        run: cmake --build build

      - name: Run tests
        run: ctest --test-dir build --output-on-failure
```

This means that whenever a developer pushes code or creates a pull request, the automated test suite can run.

If a test fails, the developer knows that something needs attention before the change is merged.

### Exercise 13: Explore Continuous Integration

Create a GitHub repository containing your GoogleTest project.

1. Push your project to GitHub.
2. Add the GitHub Actions workflow above in `.github/workflows/tests.yml`.
3. Push another change.
4. Navigate to the repository's Actions tab.
5. Examine the workflow execution.
6. Intentionally introduce a bug.
7. Push the change and observe what happens.

Why is it useful to run tests automatically whenever code is pushed?

---

## 15. Final Thoughts

Unit testing is not simply about finding bugs.

It is about developing confidence in software.

A good test suite helps developers:

- Verify that individual components behave correctly.
- Identify defects before software is released.
- Make changes without accidentally breaking existing functionality.
- Understand how a component is expected to behave.
- Refactor code with greater confidence.
- Collaborate more effectively with other developers.

Remember:

**Code that compiles is not necessarily code that works.**

**Code that works for one input is not necessarily code that works for all relevant inputs.**

Testing is an essential part of professional software development, not an activity that happens only after programming is finished.

### Final Discussion Questions

1. Is it possible to have 100% code coverage and still have bugs? Explain.
2. What is the difference between unit testing and integration testing?
3. Why should tests be independent of one another?
4. When would you use `ASSERT_EQ()` instead of `EXPECT_EQ()`?
5. What are the advantages of writing tests before implementing a function?
6. Should every function in an application have a unit test? Why or why not?
7. How can automated testing make a team of developers more productive?
8. What kinds of software are difficult to unit test, and why?

---

# Quick Reference: GoogleTest Assertions

| Assertion | Meaning |
|---|---|
| `EXPECT_EQ(a, b)` | a equals b |
| `EXPECT_NE(a, b)` | a does not equal b |
| `EXPECT_GT(a, b)` | a is greater than b |
| `EXPECT_LT(a, b)` | a is less than b |
| `EXPECT_GE(a, b)` | a is greater than or equal to b |
| `EXPECT_LE(a, b)` | a is less than or equal to b |
| `EXPECT_TRUE(condition)` | Condition is true |
| `EXPECT_FALSE(condition)` | Condition is false |
| `EXPECT_DOUBLE_EQ(a, b)` | Floating-point values are approximately equal |
| `EXPECT_NEAR(a, b, error)` | Values are within a specified tolerance |
| `EXPECT_THROW(statement, type)` | Statement throws the specified exception |
| `EXPECT_NO_THROW(statement)` | Statement does not throw an exception |
| `ASSERT_EQ(a, b)` | Equality check; stops the current test on failure |
| `ASSERT_NE(a, b)` | Inequality check; stops the current test on failure |
| `ASSERT_TRUE(condition)` | Condition check; stops the current test on failure |

**Remember:** `EXPECT_*` reports a failure and continues the test. `ASSERT_*` reports a failure and stops the current test.
