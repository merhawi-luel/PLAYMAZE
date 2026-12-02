#pragma once

#include <sstream>
#include <stdexcept>

#define CHECK(condition)                                                     \
  do {                                                                       \
    if (!(condition)) {                                                      \
      std::ostringstream message;                                            \
      message << "Check failed at " << __FILE__ << ":" << __LINE__ << ": " \
              << #condition;                                                 \
      throw std::runtime_error(message.str());                               \
    }                                                                        \
  } while (false)

#define CHECK_THROWS(statement, exceptionType)                               \
  do {                                                                       \
    bool caughtExpected = false;                                             \
    try {                                                                    \
      statement;                                                             \
    } catch (const exceptionType&) {                                         \
      caughtExpected = true;                                                 \
    }                                                                        \
    CHECK(caughtExpected);                                                   \
  } while (false)
