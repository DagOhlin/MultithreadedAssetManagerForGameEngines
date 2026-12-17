#pragma once

#include "common.hpp"
#include <string>
#include "resourceManager.hpp"
#include "test.hpp"
#include "evictionTest.hpp"

class Tests
{
public:
    Tests() = default;
    ~Tests() = default;

    void Initialize();
    void UpdateTests();

private:
    int frame = 0;
    int currentTest = 0;

    std::vector<std::unique_ptr<Test>> allTests;
};
