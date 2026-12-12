// Driver running the Osi common unit tests on OsiHiGHSSolverInterface.
#include <iostream>
#include <string>
#include <vector>

#include "OsiHiGHSSolverInterface.hpp"
#include "OsiUnitTests.hpp"

int main(int argc, char **argv) {
  std::string mpsDir = "Data-Sample";
  std::string netlibDir = "Data-Sample";
  for (int i = 1; i < argc; ++i) {
    const std::string argument = argv[i];
    if (argument.rfind("-mpsDir=", 0) == 0) {
      mpsDir = argument.substr(8);
    } else if (argument.rfind("-netlibDir=", 0) == 0) {
      netlibDir = argument.substr(11);
    } else if (argument == "-v") {
      OsiUnitTest::verbosity = 2;
    }
  }

  if (!mpsDir.empty() && mpsDir.back() != '/') {
    mpsDir += "/";
  }
  if (!netlibDir.empty() && netlibDir.back() != '/') {
    netlibDir += "/";
  }

  OsiHiGHSSolverInterface solver;
  std::vector<OsiSolverInterface *> solvers{&solver};

  OsiSolverInterfaceMpsUnitTest(solvers, netlibDir);
  OsiSolverInterfaceCommonUnitTest(&solver, mpsDir, netlibDir);

  OsiUnitTest::outcomes.print();

  int errors = 0;
  int expectedErrors = 0;
  OsiUnitTest::outcomes.getCountBySeverity(
      OsiUnitTest::TestOutcome::ERROR, errors, expectedErrors);
  std::cout << "ERRORS: " << errors << " (expected " << expectedErrors << ")\n";

  int warnings = 0;
  int expectedWarnings = 0;
  OsiUnitTest::outcomes.getCountBySeverity(
      OsiUnitTest::TestOutcome::WARNING, warnings, expectedWarnings);
  std::cout << "WARNINGS: " << warnings << " (expected " << expectedWarnings << ")\n";

  return errors > expectedErrors ? 1 : 0;
}
