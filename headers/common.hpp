#pragma once
#include <thread>
#include <mutex>
#include <iostream>
#include <vector>
#include <stdexcept>

#ifndef PACKAGE_DIR
#define PACKAGE_DIR "UNKNOWN" // Fallback
#endif

#ifndef EXE_DIR
#define EXE_DIR "UNKNOWN" // Fallback
#endif