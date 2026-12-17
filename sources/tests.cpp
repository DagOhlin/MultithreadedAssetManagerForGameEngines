#include "tests.hpp"
#include "resourceManager.hpp"

void Tests::Initialize(ID3D11Device *borrowedDevice)
{
    allTests.push_back(std::make_unique<EvictionTest>());
    allTests.back()->Initialize(borrowedDevice);
    allTests.push_back(std::make_unique<ScenarioTest>());
    allTests.back()->Initialize(borrowedDevice);

    this->borrowedDevice = borrowedDevice;
}

void Tests::UpdateTests()
{
    if (this->currentTest < this->allTests.size())
    {
        if (this->allTests.at(this->currentTest)->UpdateTest(this->frame))
        {
            this->allTests.at(this->currentTest)->Shutdown();
            this->currentTest++;
            this->frame = -1;
        }
    }

    this->frame++;
}