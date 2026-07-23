#include "run.hpp"
#include <CppUTest/CommandLineTestRunner.h>

namespace UnitTests{

int RunAllTests(int ac, char **av) {
    return CommandLineTestRunner::RunAllTests(ac, av);
}
} // namespace UnitTests