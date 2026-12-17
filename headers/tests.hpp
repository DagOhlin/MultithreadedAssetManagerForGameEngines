#pragma once

#include "common.hpp"
#include <string>
#include "resourceManager.hpp"
#include "test.hpp"
#include "evictionTest.hpp"
#include "scenarioTest.hpp"

class Tests
{
public:
    Tests() = default;
    ~Tests() = default;

    void Initialize(ID3D11Device *borrowedDevice);
    void UpdateTests();

private:
    int frame = 0;
    int currentTest = 0;

    std::vector<std::unique_ptr<Test>> allTests;

    ID3D11Device *borrowedDevice;
};
