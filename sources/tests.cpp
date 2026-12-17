#include "tests.hpp"
#include "resourceManager.hpp"

void Tests::Initialize()
{
    EvictionTest evictionTest;
    allTests.push_back(evictionTest);
}

void Tests::UpdateTests()
{
    if (this->currentTest < this->allTests.size())
    {
        if (this->allTests.at(this->currentTest).UpdateTest(this->frame))
        {
            this->currentTest++;
            this->frame = 0;
        }
    }

    this->frame++;
}