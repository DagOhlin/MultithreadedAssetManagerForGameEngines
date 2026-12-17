#pragma once

#include "test.hpp"

class EvictionTest : public Test
{
public:
    EvictionTest() = default;
    ~EvictionTest() = default;

    virtual bool UpdateTest(unsigned int frame) override;
};