#include "tests.hpp"
#include "resourceManager.hpp"

void Tests::Initialize()
{
    allTests.push_back(std::make_unique<EvictionTest>());
}

void Tests::UpdateTests()
{
    if (this->currentTest < this->allTests.size())
    {
        if (this->allTests.at(this->currentTest)->UpdateTest(this->frame))
        {
            this->currentTest++;
            this->frame = 0;
        }
    }
    std::cout << this->currentTest << std::endl;

    this->frame++;
}