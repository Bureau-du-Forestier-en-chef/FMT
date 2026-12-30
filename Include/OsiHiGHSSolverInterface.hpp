// Copyright (C) 2026, Bureau du forestier en chef (FMT project).
// This code is licensed under the terms of the Eclipse Public License (EPL).
//
// OsiHiGHSSolverInterface: COIN-OR Osi interface on top of the HiGHS solver.
// Requires HiGHS built with 32 bit HighsInt and CoinUtils with 32 bit CoinBigIndex.
#ifndef FMT_OSI_HIGHS_SOLVER_INTERFACE_H_INCLUDED
#define FMT_OSI_HIGHS_SOLVER_INTERFACE_H_INCLUDED

#ifdef FMT_WITH_OSI
#ifdef FMT_WITH_HIGHS

#include <string>
#include <vector>

#include "CoinPackedMatrix.hpp"
#include "CoinWarmStartBasis.hpp"
#include "FMTutility.h"
#include "OsiSolverInterface.hpp"

class Highs;

class FMT_EXPORT OsiHiGHSSolverInterface : virtual public OsiSolverInterface {
public:
  OsiHiGHSSolverInterface();
  OsiHiGHSSolverInterface(const OsiHiGHSSolverInterface &source);
  OsiHiGHSSolverInterface &operator=(const OsiHiGHSSolverInterface &rhs);
  ~OsiHiGHSSolverInterface() override;
  OsiSolverInterface *clone(bool copyData = true) const override;

  // ---- solve ----
  void initialSolve() override;
  void resolve() override;
  void branchAndBound() override;

  // ---- status ----
  bool isAbandoned() const override;
  bool isProvenOptimal() const override;
  bool isProvenPrimalInfeasible() const override;
  bool isProvenDualInfeasible() const override;
  bool isPrimalObjectiveLimitReached() const override;
  bool isDualObjectiveLimitReached() const override;
  bool isIterationLimitReached() const override;

  // ---- warm start / basis ----
  CoinWarmStart *getEmptyWarmStart() const override;
  CoinWarmStart *getWarmStart() const override;
  bool setWarmStart(const CoinWarmStart *warmstart) override;
  bool basisIsAvailable() const override;
  void getBasisStatus(int *cstat, int *rstat) const override;
  int setBasisStatus(const int *cstat, const int *rstat) override;

  // ---- model data ----
  int getNumCols() const override;
  int getNumRows() const override;
  CoinBigIndex getNumElements() const override;
  const double *getColLower() const override;
  const double *getColUpper() const override;
  const char *getRowSense() const override;
  const double *getRightHandSide() const override;
  const double *getRowRange() const override;
  const double *getRowLower() const override;
  const double *getRowUpper() const override;
  const double *getObjCoefficients() const override;
  double getObjSense() const override;
  bool isContinuous(int colIndex) const override;
  const CoinPackedMatrix *getMatrixByRow() const override;
  const CoinPackedMatrix *getMatrixByCol() const override;
  double getInfinity() const override;

  // ---- solution ----
  const double *getColSolution() const override;
  const double *getRowPrice() const override;
  const double *getReducedCost() const override;
  const double *getRowActivity() const override;
  double getObjValue() const override;
  int getIterationCount() const override;
  std::vector<double *> getDualRays(int maxNumRays, bool fullRay = false) const override;
  std::vector<double *> getPrimalRays(int maxNumRays) const override;

  // ---- modifications ----
  void setObjCoeff(int elementIndex, double elementValue) override;
  void setObjSense(double s) override;
  void setColLower(int elementIndex, double elementValue) override;
  void setColUpper(int elementIndex, double elementValue) override;
  void setRowLower(int elementIndex, double elementValue) override;
  void setRowUpper(int elementIndex, double elementValue) override;
  void setRowType(int index, char sense, double rightHandSide, double range) override;
  void setColSolution(const double *colsol) override;
  void setRowPrice(const double *rowprice) override;
  void setContinuous(int index) override;
  void setInteger(int index) override;

  void addCol(const CoinPackedVectorBase &vec, const double collb,
                      const double colub, const double obj) override;
  void deleteCols(const int num, const int *colIndices) override;
  void addRow(const CoinPackedVectorBase &vec, const double rowlb,
                      const double rowub) override;
  void addRow(const CoinPackedVectorBase &vec, const char rowsen,
                      const double rowrhs, const double rowrng) override;
  void deleteRows(const int num, const int *rowIndices) override;

  void loadProblem(const CoinPackedMatrix &matrix, const double *collb,
                           const double *colub, const double *obj,
                           const double *rowlb, const double *rowub) override;
  void assignProblem(CoinPackedMatrix *&matrix, double *&collb,
                             double *&colub, double *&obj, double *&rowlb,
                             double *&rowub) override;
  void loadProblem(const CoinPackedMatrix &matrix, const double *collb,
                           const double *colub, const double *obj,
                           const char *rowsen, const double *rowrhs,
                           const double *rowrng) override;
  void assignProblem(CoinPackedMatrix *&matrix, double *&collb,
                             double *&colub, double *&obj, char *&rowsen,
                             double *&rowrhs, double *&rowrng) override;
  void loadProblem(const int numcols, const int numrows,
                           const CoinBigIndex *start, const int *index,
                           const double *value, const double *collb,
                           const double *colub, const double *obj,
                           const double *rowlb, const double *rowub) override;
  void loadProblem(const int numcols, const int numrows,
                           const CoinBigIndex *start, const int *index,
                           const double *value, const double *collb,
                           const double *colub, const double *obj,
                           const char *rowsen, const double *rowrhs,
                           const double *rowrng) override;

  void writeMps(const char *filename, const char *extension = "mps",
                        double objSense = 0.0) const override;
  void applyRowCut(const OsiRowCut &rc) override;
  void applyColCut(const OsiColCut &cc) override;

  void reset() override;
  bool setDblParam(OsiDblParam key, double value) override;

  /// Direct access to the underlying HiGHS object (e.g. to set solver options).
  Highs &highs() const { return *highs_; }

private:
  void init();
  bool fetchBasisStatus(int *cstat, int *rstat) const;
  bool pushBasisStatus(const int *cstat, const int *rstat);
  void freeCachedRowData() const;
  void freeCachedMatrices() const;
  void freeCachedResults() const;
  void freeAllCached() const;
  void applyOptions();
  void setHiGHSIntegrality(bool mip);
  void runSolver(bool fromScratch, bool mip);
  void cacheSolution();
  void ensureResultSizes() const;
  static void senseToBounds(char sense, double rhs, double range, double inf,
                            double &lower, double &upper);

  Highs *highs_;
  std::vector<char> integer_;      // 1 for integer columns
  bool highsHasIntegrality_;       // integrality currently pushed to HiGHS
  int modelStatus_;                // HighsModelStatus of the last run
  bool ranMip_;                    // last run was branchAndBound
  int iterationCount_;

  mutable char *rowsense_;
  mutable double *rhs_;
  mutable double *rowrange_;
  mutable CoinPackedMatrix *matrixByCol_;
  mutable CoinPackedMatrix *matrixByRow_;
  mutable std::vector<double> colsol_, rowact_, rowprice_, redcost_;
};

#endif // FMT_WITH_HIGHS
#endif // FMT_WITH_OSI

#endif // FMT_OSI_HIGHS_SOLVER_INTERFACE_H_INCLUDED
