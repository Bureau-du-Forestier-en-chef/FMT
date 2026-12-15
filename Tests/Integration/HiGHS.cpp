// Copyright (c) 2026 Gouvernement du Québec
// SPDX-License-Identifier: LiLiQ-R-1.1
// License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt

#include "FMTLpSolver.h"

#include <gtest/gtest.h>

#include <memory>

#include "FMTObject.h"
#include "FMTSolverLogger.h"
#include "OsiHiGHSSolverInterface.hpp"
#include "CoinPackedVector.hpp"

namespace Models {
namespace {

FMTLpSolver makeSolver() {
  FMTLpSolver solver(FMTSolverInterface::HIGHS, "", "", "HiGHS integration");
  solver.addCol(0, nullptr, nullptr, 0.0, 10.0, 1.0);

  const int column = 0;
  const double coefficient = 1.0;
  solver.addRow(1, &column, &coefficient, 1.0, 10.0);
  return solver;
}

void expectOptimalUnitSolution(const FMTLpSolver& solver, double expected) {
  ASSERT_NE(solver.getColSolution(), nullptr);
  EXPECT_NEAR(solver.getObjValue(), expected, 1.0e-8);
  EXPECT_NEAR(solver.getColSolution()[0], expected, 1.0e-8);
}

class ScopedSolverLogLevel {
public:
  explicit ScopedSolverLogLevel(Logging::FMTSolverLogger& logger, int level)
      : logger_(logger), originalLevel_(logger.logLevel()) {
    logger_.setLogLevel(level);
  }

  ~ScopedSolverLogLevel() { logger_.setLogLevel(originalLevel_); }

private:
  Logging::FMTSolverLogger& logger_;
  int originalLevel_;
};

TEST(FMTHiGHS, SolvesLinearProgramAndResolvesAfterBoundChange) {
  // Arrange
  Logging::FMTLogger* logger = Core::FMTObject::getLogger();
  ASSERT_NE(logger, nullptr);
  Logging::FMTSolverLogger* solverLogger = logger->getSolverLogger();
  ASSERT_NE(solverLogger, nullptr);
  ScopedSolverLogLevel logLevel(*solverLogger, 2);

  FMTLpSolver solver = makeSolver();
  solver.passInMessageHandler(*logger);

  // Act
  ASSERT_TRUE(solver.initialSolve());
  expectOptimalUnitSolution(solver, 1.0);

  const int changedColumn = 0;
  const double changedBounds[] = {2.0, 10.0};
  solver.setColSetBounds(&changedColumn, &changedColumn + 1, changedBounds);
  ASSERT_TRUE(solver.resolve());

  // Assert
  expectOptimalUnitSolution(solver, 2.0);
}

TEST(FMTHiGHS, ForwardsLoggerAndKeepsItAliveAcrossCopies) {
  Logging::FMTLogger* logger = Core::FMTObject::getLogger();
  ASSERT_NE(logger, nullptr);
  Logging::FMTSolverLogger* solverLogger = logger->getSolverLogger();
  ASSERT_NE(solverLogger, nullptr);

  const int originalLevel = solverLogger->logLevel();
  std::unique_ptr<FMTLpSolver> copied;
  std::unique_ptr<FMTLpSolver> assigned;
  {
    FMTLpSolver original = makeSolver();

    solverLogger->setLogLevel(0);
    original.passInMessageHandler(*logger);
    ASSERT_TRUE(original.initialSolve());

    solverLogger->setLogLevel(2);
    original.passInMessageHandler(*logger);
    ASSERT_TRUE(original.resolve());

    copied = std::make_unique<FMTLpSolver>(original);
    assigned = std::make_unique<FMTLpSolver>(original);
    *assigned = original;
    expectOptimalUnitSolution(original, 1.0);
  }

  // The source solver is gone. Its logger must remain alive through the
  // copied FMTLpSolver instances and their rebound Osi message handlers.
  ASSERT_TRUE(copied->resolve());
  expectOptimalUnitSolution(*copied, 1.0);
  ASSERT_TRUE(assigned->resolve());
  expectOptimalUnitSolution(*assigned, 1.0);
  solverLogger->setLogLevel(originalLevel);
}

TEST(FMTHiGHS, SolvesQuietlyWithoutAnOsiMessageHandler) {
  OsiHiGHSSolverInterface solver;
  CoinPackedVector emptyColumn;
  solver.addCol(emptyColumn, 0.0, 10.0, 1.0);

  CoinPackedVector lowerBoundRow;
  lowerBoundRow.insert(0, 1.0);
  solver.addRow(lowerBoundRow, 1.0, 10.0);

  solver.initialSolve();
  ASSERT_TRUE(solver.isProvenOptimal());
  EXPECT_NEAR(solver.getObjValue(), 1.0, 1.0e-8);
}

} // namespace
} // namespace Models
