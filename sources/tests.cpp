#include "tests.hpp"
#include "resourceManager.hpp"

void Tests::UpdateTests()
{
    this->TestResourceEviction();
    this->frame++;
}

void Tests::TestResourceEviction()
{
    resourceManager.LoadMesh();
}