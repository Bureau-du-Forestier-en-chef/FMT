// Copyright (C) 2026, Bureau du forestier en chef (FMT project).
// This code is licensed under the terms of the Eclipse Public License (EPL).

#ifdef FMT_WITH_OSI
#ifdef FMT_WITH_HIGHS

#include "OsiHiGHSSolverInterface.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <type_traits>

#include "CoinError.hpp"
#include "CoinPackedVector.hpp"
#include "Highs.h"
#include "OsiColCut.hpp"
#include "OsiRowCut.hpp"

static_assert(std::is_same<HighsInt, int>::value,
              "OsiHiGHS needs HiGHS built with 32 bit HighsInt");
static_assert(std::is_same<CoinBigIndex, int>::value,
              "OsiHiGHS needs CoinUtils built with 32 bit CoinBigIndex");

namespace {
// Osi basis status values (CoinWarmStartBasis::Status).
const int kFree = 0, kBasic = 1, kAtUpper = 2, kAtLower = 3;

std::vector<int> sortedUnique(int num, const int *idx) {
  std::vector<int> v(idx, idx + num);
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  return v;
}
} // namespace

// ---------------------------------------------------------------------------
// construction
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::init() {
  highs_ = new Highs();
  highs_->setOptionValue("output_flag", false);
  highsHasIntegrality_ = false;
  modelStatus_ = static_cast<int>(HighsModelStatus::kNotset);
  ranMip_ = false;
  iterationCount_ = 0;
  rowsense_ = nullptr;
  rhs_ = nullptr;
  rowrange_ = nullptr;
  matrixByCol_ = nullptr;
  matrixByRow_ = nullptr;
}

OsiHiGHSSolverInterface::OsiHiGHSSolverInterface() : OsiSolverInterface() {
  init();
  setInitialData();
  setStrParam(OsiSolverName, "HiGHS");
}

OsiHiGHSSolverInterface::OsiHiGHSSolverInterface(
    const OsiHiGHSSolverInterface &source)
    : OsiSolverInterface(source) {
  init();
  highs_->passOptions(source.highs_->getOptions());
  if (source.getNumCols() > 0 || source.getNumRows() > 0) {
    highs_->passModel(source.highs_->getLp());
  }
  highs_->changeObjectiveSense(source.highs_->getLp().sense_);
  integer_ = source.integer_;
  modelStatus_ = source.modelStatus_;
  iterationCount_ = source.iterationCount_;
  const HighsBasis &basis = source.highs_->getBasis();
  if (basis.valid) {
    highs_->setBasis(basis);
  }
  colsol_ = source.colsol_;
  rowact_ = source.rowact_;
  rowprice_ = source.rowprice_;
  redcost_ = source.redcost_;
}

OsiHiGHSSolverInterface &
OsiHiGHSSolverInterface::operator=(const OsiHiGHSSolverInterface &rhs) {
  if (this != &rhs) {
    OsiSolverInterface::operator=(rhs);
    freeAllCached();
    delete highs_;
    init();
    highs_->passOptions(rhs.highs_->getOptions());
    if (rhs.getNumCols() > 0 || rhs.getNumRows() > 0) {
      highs_->passModel(rhs.highs_->getLp());
    }
    highs_->changeObjectiveSense(rhs.highs_->getLp().sense_);
    integer_ = rhs.integer_;
    modelStatus_ = rhs.modelStatus_;
    iterationCount_ = rhs.iterationCount_;
    const HighsBasis &basis = rhs.highs_->getBasis();
    if (basis.valid) {
      highs_->setBasis(basis);
    }
    colsol_ = rhs.colsol_;
    rowact_ = rhs.rowact_;
    rowprice_ = rhs.rowprice_;
    redcost_ = rhs.redcost_;
  }
  return *this;
}

OsiHiGHSSolverInterface::~OsiHiGHSSolverInterface() {
  freeAllCached();
  delete highs_;
}

OsiSolverInterface *OsiHiGHSSolverInterface::clone(bool copyData) const {
  if (copyData) {
    return new OsiHiGHSSolverInterface(*this);
  }
  return new OsiHiGHSSolverInterface();
}

void OsiHiGHSSolverInterface::reset() {
  freeAllCached();
  delete highs_;
  init();
  integer_.clear();
  colsol_.clear();
  rowact_.clear();
  rowprice_.clear();
  redcost_.clear();
  setInitialData();
  setStrParam(OsiSolverName, "HiGHS");
}

// ---------------------------------------------------------------------------
// caches
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::freeCachedRowData() const {
  delete[] rowsense_;
  delete[] rhs_;
  delete[] rowrange_;
  rowsense_ = nullptr;
  rhs_ = nullptr;
  rowrange_ = nullptr;
}

void OsiHiGHSSolverInterface::freeCachedMatrices() const {
  delete matrixByCol_;
  delete matrixByRow_;
  matrixByCol_ = nullptr;
  matrixByRow_ = nullptr;
}

void OsiHiGHSSolverInterface::freeCachedResults() const {
  colsol_.clear();
  rowact_.clear();
  rowprice_.clear();
  redcost_.clear();
}

void OsiHiGHSSolverInterface::freeAllCached() const {
  freeCachedRowData();
  freeCachedMatrices();
}

void OsiHiGHSSolverInterface::ensureResultSizes() const {
  const size_t n = static_cast<size_t>(getNumCols());
  const size_t m = static_cast<size_t>(getNumRows());
  if (colsol_.size() != n) colsol_.assign(n, 0.0);
  if (redcost_.size() != n) redcost_.assign(n, 0.0);
  if (rowact_.size() != m) rowact_.assign(m, 0.0);
  if (rowprice_.size() != m) rowprice_.assign(m, 0.0);
}

void OsiHiGHSSolverInterface::senseToBounds(char sense, double rhs,
                                            double range, double inf,
                                            double &lower, double &upper) {
  switch (sense) {
  case 'E':
    lower = upper = rhs;
    break;
  case 'L':
    lower = -inf;
    upper = rhs;
    break;
  case 'G':
    lower = rhs;
    upper = inf;
    break;
  case 'R':
    lower = rhs - range;
    upper = rhs;
    break;
  default: // 'N'
    lower = -inf;
    upper = inf;
    break;
  }
}

// ---------------------------------------------------------------------------
// solving
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::applyOptions() {
  int iterLimit = 0;
  if (getIntParam(OsiMaxNumIteration, iterLimit) && iterLimit > 0) {
    highs_->setOptionValue("simplex_iteration_limit", iterLimit);
  }
  double tol = 0.0;
  if (getDblParam(OsiPrimalTolerance, tol) && tol >= 1e-10) {
    highs_->setOptionValue("primal_feasibility_tolerance", tol);
  }
  if (getDblParam(OsiDualTolerance, tol) && tol >= 1e-10) {
    highs_->setOptionValue("dual_feasibility_tolerance", tol);
  }
  const bool print = messageHandler() != nullptr && messageHandler()->logLevel() > 1;
  highs_->setOptionValue("output_flag", print);
}

void OsiHiGHSSolverInterface::setHiGHSIntegrality(bool mip) {
  if (mip == highsHasIntegrality_) return;
  const int n = getNumCols();
  if (n > 0) {
    std::vector<HighsVarType> types(static_cast<size_t>(n),
                                    HighsVarType::kContinuous);
    if (mip) {
      for (int j = 0; j < n; ++j) {
        if (integer_[j]) types[j] = HighsVarType::kInteger;
      }
    }
    highs_->changeColsIntegrality(0, n - 1, types.data());
  }
  highsHasIntegrality_ = mip;
}

void OsiHiGHSSolverInterface::runSolver(bool fromScratch, bool mip) {
  applyOptions();
  setHiGHSIntegrality(mip);
  bool presolve = false;
  if (mip) {
    highs_->setOptionValue("presolve", std::string("choose"));
  } else {
    getHintParam(fromScratch ? OsiDoPresolveInInitial : OsiDoPresolveInResolve,
                 presolve);
    highs_->setOptionValue("presolve", std::string(presolve ? "on" : "off"));
  }
  if (fromScratch) highs_->clearSolver();
  highs_->run();
  modelStatus_ = static_cast<int>(highs_->getModelStatus());
  if (!mip && presolve &&
      modelStatus_ == static_cast<int>(HighsModelStatus::kUnboundedOrInfeasible)) {
    // Presolve could not tell infeasible from unbounded: solve again without it.
    highs_->setOptionValue("presolve", std::string("off"));
    highs_->run();
    modelStatus_ = static_cast<int>(highs_->getModelStatus());
  }
  const HighsInfo &info = highs_->getInfo();
  iterationCount_ = static_cast<int>(info.simplex_iteration_count +
                                     info.ipm_iteration_count);
  ranMip_ = mip;
  cacheSolution();
}

void OsiHiGHSSolverInterface::cacheSolution() {
  const HighsSolution &sol = highs_->getSolution();
  const size_t n = static_cast<size_t>(getNumCols());
  const size_t m = static_cast<size_t>(getNumRows());
  colsol_.assign(n, 0.0);
  redcost_.assign(n, 0.0);
  rowact_.assign(m, 0.0);
  rowprice_.assign(m, 0.0);
  if (sol.value_valid && sol.col_value.size() == n && sol.row_value.size() == m) {
    colsol_ = sol.col_value;
    rowact_ = sol.row_value;
  }
  if (sol.dual_valid && sol.col_dual.size() == n && sol.row_dual.size() == m) {
    redcost_ = sol.col_dual;
    rowprice_ = sol.row_dual;
  }
}

void OsiHiGHSSolverInterface::initialSolve() { runSolver(true, false); }
void OsiHiGHSSolverInterface::resolve() { runSolver(false, false); }
void OsiHiGHSSolverInterface::branchAndBound() { runSolver(true, true); }

// ---------------------------------------------------------------------------
// status
// ---------------------------------------------------------------------------

bool OsiHiGHSSolverInterface::isAbandoned() const {
  switch (static_cast<HighsModelStatus>(modelStatus_)) {
  case HighsModelStatus::kNotset:
  case HighsModelStatus::kLoadError:
  case HighsModelStatus::kModelError:
  case HighsModelStatus::kPresolveError:
  case HighsModelStatus::kSolveError:
  case HighsModelStatus::kPostsolveError:
  case HighsModelStatus::kUnknown:
    return true;
  default:
    return false;
  }
}

bool OsiHiGHSSolverInterface::isProvenOptimal() const {
  const HighsModelStatus s = static_cast<HighsModelStatus>(modelStatus_);
  return s == HighsModelStatus::kOptimal || s == HighsModelStatus::kModelEmpty;
}

bool OsiHiGHSSolverInterface::isProvenPrimalInfeasible() const {
  return static_cast<HighsModelStatus>(modelStatus_) == HighsModelStatus::kInfeasible;
}

bool OsiHiGHSSolverInterface::isProvenDualInfeasible() const {
  return static_cast<HighsModelStatus>(modelStatus_) == HighsModelStatus::kUnbounded;
}

bool OsiHiGHSSolverInterface::isPrimalObjectiveLimitReached() const {
  double limit = 0.0;
  if (!isProvenOptimal() || !getDblParam(OsiPrimalObjectiveLimit, limit)) return false;
  const double s = getObjSense();
  return s * getObjValue() <= s * limit;
}

bool OsiHiGHSSolverInterface::isDualObjectiveLimitReached() const {
  double limit = 0.0;
  if (!isProvenOptimal() || !getDblParam(OsiDualObjectiveLimit, limit)) return false;
  const double s = getObjSense();
  return s * getObjValue() >= s * limit;
}

bool OsiHiGHSSolverInterface::setDblParam(OsiDblParam key, double value) {
  if (key == OsiObjOffset) {
    highs_->changeObjectiveOffset(-value); // Osi: objective = c'x - OsiObjOffset
  }
  return OsiSolverInterface::setDblParam(key, value);
}

bool OsiHiGHSSolverInterface::isIterationLimitReached() const {
  return static_cast<HighsModelStatus>(modelStatus_) == HighsModelStatus::kIterationLimit;
}

// ---------------------------------------------------------------------------
// basis / warm start
// ---------------------------------------------------------------------------

bool OsiHiGHSSolverInterface::basisIsAvailable() const {
  const HighsBasis &b = highs_->getBasis();
  return b.valid && static_cast<int>(b.col_status.size()) == getNumCols() &&
         static_cast<int>(b.row_status.size()) == getNumRows();
}

void OsiHiGHSSolverInterface::getBasisStatus(int *cstat, int *rstat) const {
  if (!fetchBasisStatus(cstat, rstat)) {
    throw CoinError("No basis available", "getBasisStatus",
                    "OsiHiGHSSolverInterface");
  }
}

int OsiHiGHSSolverInterface::setBasisStatus(const int *cstat, const int *rstat) {
  return pushBasisStatus(cstat, rstat) ? 1 : 0;
}

bool OsiHiGHSSolverInterface::fetchBasisStatus(int *cstat, int *rstat) const {
  const HighsBasis &b = highs_->getBasis();
  const int n = getNumCols();
  const int m = getNumRows();
  if (!b.valid || static_cast<int>(b.col_status.size()) != n ||
      static_cast<int>(b.row_status.size()) != m) {
    return false;
  }
  const HighsLp &lp = highs_->getLp();
  for (int j = 0; j < n; ++j) {
    switch (b.col_status[j]) {
    case HighsBasisStatus::kBasic: cstat[j] = kBasic; break;
    case HighsBasisStatus::kUpper: cstat[j] = kAtUpper; break;
    case HighsBasisStatus::kZero: cstat[j] = kFree; break;
    default: cstat[j] = kAtLower; break;
    }
  }
  // Osi row status refers to the artificial variable (rhs - activity):
  // activity at the upper bound is "at lower", activity at the lower bound
  // is "at upper", fixed rows are "at lower".
  for (int i = 0; i < m; ++i) {
    const HighsBasisStatus s = b.row_status[i];
    if (s == HighsBasisStatus::kBasic) {
      rstat[i] = kBasic;
    } else if (lp.row_lower_[i] == lp.row_upper_[i]) {
      rstat[i] = kAtLower;
    } else if (s == HighsBasisStatus::kUpper) {
      rstat[i] = kAtLower;
    } else if (s == HighsBasisStatus::kLower) {
      rstat[i] = kAtUpper;
    } else if (s == HighsBasisStatus::kZero) {
      rstat[i] = kFree;
    } else {
      rstat[i] = kAtLower;
    }
  }
  return true;
}

bool OsiHiGHSSolverInterface::pushBasisStatus(const int *cstat, const int *rstat) {
  const int n = getNumCols();
  const int m = getNumRows();
  const HighsLp &lp = highs_->getLp();
  HighsBasis b;
  b.col_status.resize(n);
  b.row_status.resize(m);
  int numBasic = 0;
  for (int j = 0; j < n; ++j) {
    switch (cstat[j]) {
    case kBasic: b.col_status[j] = HighsBasisStatus::kBasic; ++numBasic; break;
    case kAtUpper: b.col_status[j] = HighsBasisStatus::kUpper; break;
    case kFree: b.col_status[j] = HighsBasisStatus::kZero; break;
    default: b.col_status[j] = HighsBasisStatus::kLower; break;
    }
  }
  for (int i = 0; i < m; ++i) {
    switch (rstat[i]) {
    case kBasic: b.row_status[i] = HighsBasisStatus::kBasic; ++numBasic; break;
    case kAtUpper: b.row_status[i] = HighsBasisStatus::kLower; break;
    case kFree: b.row_status[i] = HighsBasisStatus::kZero; break;
    default:
      b.row_status[i] = (lp.row_lower_[i] == lp.row_upper_[i])
                            ? HighsBasisStatus::kLower
                            : HighsBasisStatus::kUpper;
      break;
    }
  }
  if (numBasic != m) return false;
  b.valid = true;
  b.alien = false;
  return highs_->setBasis(b) == HighsStatus::kOk;
}

CoinWarmStart *OsiHiGHSSolverInterface::getEmptyWarmStart() const {
  return new CoinWarmStartBasis();
}

CoinWarmStart *OsiHiGHSSolverInterface::getWarmStart() const {
  const int n = getNumCols();
  const int m = getNumRows();
  std::vector<int> cstat(static_cast<size_t>(n)), rstat(static_cast<size_t>(m));
  if (!fetchBasisStatus(cstat.data(), rstat.data())) return nullptr;
  CoinWarmStartBasis *ws = new CoinWarmStartBasis();
  ws->setSize(n, m);
  for (int j = 0; j < n; ++j)
    ws->setStructStatus(j, CoinWarmStartBasis::Status(cstat[j]));
  for (int i = 0; i < m; ++i)
    ws->setArtifStatus(i, CoinWarmStartBasis::Status(rstat[i]));
  return ws;
}

bool OsiHiGHSSolverInterface::setWarmStart(const CoinWarmStart *warmstart) {
  if (warmstart == nullptr) {
    return highs_->setBasis() == HighsStatus::kOk; // slack basis
  }
  const CoinWarmStartBasis *ws = dynamic_cast<const CoinWarmStartBasis *>(warmstart);
  if (ws == nullptr) return false;
  const int n = getNumCols();
  const int m = getNumRows();
  if (ws->getNumStructural() != n || ws->getNumArtificial() != m) return false;
  std::vector<int> cstat(static_cast<size_t>(n)), rstat(static_cast<size_t>(m));
  for (int j = 0; j < n; ++j) cstat[j] = ws->getStructStatus(j);
  for (int i = 0; i < m; ++i) rstat[i] = ws->getArtifStatus(i);
  return pushBasisStatus(cstat.data(), rstat.data());
}

// ---------------------------------------------------------------------------
// model data
// ---------------------------------------------------------------------------

int OsiHiGHSSolverInterface::getNumCols() const { return highs_->getNumCol(); }
int OsiHiGHSSolverInterface::getNumRows() const { return highs_->getNumRow(); }
CoinBigIndex OsiHiGHSSolverInterface::getNumElements() const {
  return highs_->getLp().a_matrix_.numNz();
}
double OsiHiGHSSolverInterface::getInfinity() const { return kHighsInf; }

const double *OsiHiGHSSolverInterface::getColLower() const {
  return highs_->getLp().col_lower_.data();
}
const double *OsiHiGHSSolverInterface::getColUpper() const {
  return highs_->getLp().col_upper_.data();
}
const double *OsiHiGHSSolverInterface::getRowLower() const {
  return highs_->getLp().row_lower_.data();
}
const double *OsiHiGHSSolverInterface::getRowUpper() const {
  return highs_->getLp().row_upper_.data();
}
const double *OsiHiGHSSolverInterface::getObjCoefficients() const {
  return highs_->getLp().col_cost_.data();
}
double OsiHiGHSSolverInterface::getObjSense() const {
  return highs_->getLp().sense_ == ObjSense::kMinimize ? 1.0 : -1.0;
}
bool OsiHiGHSSolverInterface::isContinuous(int colIndex) const {
  return integer_[colIndex] == 0;
}

const char *OsiHiGHSSolverInterface::getRowSense() const {
  if (getNumRows() == 0) return nullptr;
  if (rowsense_ == nullptr) {
    const HighsLp &lp = highs_->getLp();
    const int m = getNumRows();
    rowsense_ = new char[m > 0 ? m : 1];
    rhs_ = new double[m > 0 ? m : 1];
    rowrange_ = new double[m > 0 ? m : 1];
    for (int i = 0; i < m; ++i) {
      const double lo = lp.row_lower_[i];
      const double up = lp.row_upper_[i];
      rowrange_[i] = 0.0;
      if (lo <= -kHighsInf && up >= kHighsInf) {
        rowsense_[i] = 'N';
        rhs_[i] = 0.0;
      } else if (lo <= -kHighsInf) {
        rowsense_[i] = 'L';
        rhs_[i] = up;
      } else if (up >= kHighsInf) {
        rowsense_[i] = 'G';
        rhs_[i] = lo;
      } else if (lo == up) {
        rowsense_[i] = 'E';
        rhs_[i] = up;
      } else {
        rowsense_[i] = 'R';
        rhs_[i] = up;
        rowrange_[i] = up - lo;
      }
    }
  }
  return rowsense_;
}

const double *OsiHiGHSSolverInterface::getRightHandSide() const {
  getRowSense();
  return rhs_;
}

const double *OsiHiGHSSolverInterface::getRowRange() const {
  getRowSense();
  return rowrange_;
}

const CoinPackedMatrix *OsiHiGHSSolverInterface::getMatrixByCol() const {
  if (matrixByCol_ == nullptr) {
    HighsSparseMatrix colwiseMatrix = highs_->getLp().a_matrix_;
    colwiseMatrix.ensureColwise();
    const HighsSparseMatrix &a = colwiseMatrix;
    const int n = getNumCols();
    const int m = getNumRows();
    static const int emptyIndex[1] = {0};
    static const double emptyValue[1] = {0.0};
    const int nz = a.numNz();
    matrixByCol_ = new CoinPackedMatrix(
        true, m, n, nz, nz > 0 ? a.value_.data() : emptyValue,
        nz > 0 ? a.index_.data() : emptyIndex, a.start_.data(), nullptr);
  }
  return matrixByCol_;
}

const CoinPackedMatrix *OsiHiGHSSolverInterface::getMatrixByRow() const {
  if (matrixByRow_ == nullptr) {
    matrixByRow_ = new CoinPackedMatrix();
    matrixByRow_->reverseOrderedCopyOf(*getMatrixByCol());
  }
  return matrixByRow_;
}

// ---------------------------------------------------------------------------
// solution
// ---------------------------------------------------------------------------

const double *OsiHiGHSSolverInterface::getColSolution() const {
  ensureResultSizes();
  return colsol_.data();
}
const double *OsiHiGHSSolverInterface::getRowPrice() const {
  ensureResultSizes();
  return rowprice_.data();
}
const double *OsiHiGHSSolverInterface::getReducedCost() const {
  ensureResultSizes();
  return redcost_.data();
}
const double *OsiHiGHSSolverInterface::getRowActivity() const {
  ensureResultSizes();
  return rowact_.data();
}

double OsiHiGHSSolverInterface::getObjValue() const {
  ensureResultSizes();
  const HighsLp &lp = highs_->getLp();
  double value = lp.offset_;
  for (size_t j = 0; j < colsol_.size(); ++j) value += lp.col_cost_[j] * colsol_[j];
  return value;
}

int OsiHiGHSSolverInterface::getIterationCount() const { return iterationCount_; }

std::vector<double *> OsiHiGHSSolverInterface::getDualRays(int maxNumRays,
                                                           bool fullRay) const {
  if (fullRay) {
    throw CoinError("Full dual rays are not supported", "getDualRays",
                    "OsiHiGHSSolverInterface");
  }
  std::vector<double *> rays;
  if (maxNumRays < 1) return rays;
  const int m = getNumRows();
  double *ray = new double[m > 0 ? m : 1];
  bool has = false;
  highs_->getDualRay(has, ray);
  if (has) {
    for (int i = 0; i < m; ++i) ray[i] = -ray[i];
    rays.push_back(ray);
  } else {
    delete[] ray;
  }
  return rays;
}

std::vector<double *> OsiHiGHSSolverInterface::getPrimalRays(int maxNumRays) const {
  std::vector<double *> rays;
  if (maxNumRays < 1) return rays;
  const int n = getNumCols();
  double *ray = new double[n > 0 ? n : 1];
  bool has = false;
  highs_->getPrimalRay(has, ray);
  if (has) {
    rays.push_back(ray);
  } else {
    delete[] ray;
  }
  return rays;
}

// ---------------------------------------------------------------------------
// modifications
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::setObjCoeff(int i, double v) {
  highs_->changeColCost(i, v);
}

void OsiHiGHSSolverInterface::setObjSense(double s) {
  highs_->changeObjectiveSense(s < 0.0 ? ObjSense::kMaximize : ObjSense::kMinimize);
}

void OsiHiGHSSolverInterface::setColLower(int i, double v) {
  highs_->changeColBounds(i, v, highs_->getLp().col_upper_[i]);
}

void OsiHiGHSSolverInterface::setColUpper(int i, double v) {
  highs_->changeColBounds(i, highs_->getLp().col_lower_[i], v);
}

void OsiHiGHSSolverInterface::setRowLower(int i, double v) {
  freeCachedRowData();
  highs_->changeRowBounds(i, v, highs_->getLp().row_upper_[i]);
}

void OsiHiGHSSolverInterface::setRowUpper(int i, double v) {
  freeCachedRowData();
  highs_->changeRowBounds(i, highs_->getLp().row_lower_[i], v);
}

void OsiHiGHSSolverInterface::setRowType(int i, char sense, double rhs,
                                         double range) {
  double lo, up;
  senseToBounds(sense, rhs, range, kHighsInf, lo, up);
  freeCachedRowData();
  highs_->changeRowBounds(i, lo, up);
}

void OsiHiGHSSolverInterface::setColSolution(const double *colsol) {
  const size_t n = static_cast<size_t>(getNumCols());
  const size_t m = static_cast<size_t>(getNumRows());
  if (colsol != nullptr) {
    colsol_.assign(colsol, colsol + n);
  } else {
    colsol_.assign(n, 0.0);
  }
  rowact_.assign(m, 0.0);
  if (n > 0 && m > 0) getMatrixByRow()->times(colsol_.data(), rowact_.data());
}

void OsiHiGHSSolverInterface::setRowPrice(const double *rowprice) {
  const size_t n = static_cast<size_t>(getNumCols());
  const size_t m = static_cast<size_t>(getNumRows());
  if (rowprice != nullptr) {
    rowprice_.assign(rowprice, rowprice + m);
  } else {
    rowprice_.assign(m, 0.0);
  }
  redcost_.assign(n, 0.0);
  if (n > 0 && m > 0) getMatrixByCol()->transposeTimes(rowprice_.data(), redcost_.data());
  const double *cost = getObjCoefficients();
  for (size_t j = 0; j < n; ++j) redcost_[j] = cost[j] - redcost_[j];
}

void OsiHiGHSSolverInterface::setContinuous(int index) {
  integer_[index] = 0;
}

void OsiHiGHSSolverInterface::setInteger(int index) { integer_[index] = 1; }

void OsiHiGHSSolverInterface::addCol(const CoinPackedVectorBase &vec,
                                     const double collb, const double colub,
                                     const double obj) {
  freeCachedMatrices();
  freeCachedResults();
  highs_->addCol(obj, collb, colub, vec.getNumElements(), vec.getIndices(),
                 vec.getElements());
  integer_.push_back(0);
}

void OsiHiGHSSolverInterface::deleteCols(const int num, const int *colIndices) {
  if (num <= 0) return;
  const std::vector<int> del = sortedUnique(num, colIndices);
  freeCachedMatrices();
  freeCachedResults();
  highs_->deleteCols(static_cast<int>(del.size()), del.data());
  if (!getColNames().empty()) {
    for (int k = static_cast<int>(del.size()) - 1; k >= 0; --k) deleteColNames(del[k], 1);
  }
  std::vector<char> kept;
  size_t d = 0;
  for (size_t j = 0; j < integer_.size(); ++j) {
    if (d < del.size() && del[d] == static_cast<int>(j)) {
      ++d;
    } else {
      kept.push_back(integer_[j]);
    }
  }
  integer_.swap(kept);
}

void OsiHiGHSSolverInterface::addRow(const CoinPackedVectorBase &vec,
                                     const double rowlb, const double rowub) {
  freeCachedMatrices();
  freeCachedRowData();
  freeCachedResults();
  double lo = rowlb, up = rowub;
  if (lo >= kHighsInf || up <= -kHighsInf) {
    // Contradicting sides (lower = +inf or upper = -inf): HiGHS rejects such
    // bounds, so use finite inconsistent ones; the model is then infeasible.
    lo = 1.0;
    up = -1.0;
  }
  highs_->addRow(lo, up, vec.getNumElements(), vec.getIndices(), vec.getElements());
}

void OsiHiGHSSolverInterface::addRow(const CoinPackedVectorBase &vec,
                                     const char rowsen, const double rowrhs,
                                     const double rowrng) {
  double lo, up;
  senseToBounds(rowsen, rowrhs, rowrng, kHighsInf, lo, up);
  addRow(vec, lo, up);
}

void OsiHiGHSSolverInterface::deleteRows(const int num, const int *rowIndices) {
  if (num <= 0) return;
  const std::vector<int> del = sortedUnique(num, rowIndices);
  freeCachedMatrices();
  freeCachedRowData();
  freeCachedResults();
  highs_->deleteRows(static_cast<int>(del.size()), del.data());
  if (!getRowNames().empty()) {
    for (int k = static_cast<int>(del.size()) - 1; k >= 0; --k) deleteRowNames(del[k], 1);
  }
}

// ---------------------------------------------------------------------------
// loading
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::loadProblem(
    const int numcols, const int numrows, const CoinBigIndex *start,
    const int *index, const double *value, const double *collb,
    const double *colub, const double *obj, const double *rowlb,
    const double *rowub) {
  const ObjSense sense = highs_->getLp().sense_;
  double objOffset = 0.0;
  getDblParam(OsiObjOffset, objOffset);
  freeAllCached();
  freeCachedResults();
  highs_->clearModel();
  highsHasIntegrality_ = false;
  modelStatus_ = static_cast<int>(HighsModelStatus::kNotset);
  integer_.assign(static_cast<size_t>(numcols), 0);

  const size_t n = static_cast<size_t>(numcols);
  const size_t m = static_cast<size_t>(numrows);
  std::vector<double> cl(n, 0.0), cu(n, kHighsInf), c(n, 0.0);
  std::vector<double> rl(m, -kHighsInf), ru(m, kHighsInf);
  if (collb) cl.assign(collb, collb + n);
  if (colub) cu.assign(colub, colub + n);
  if (obj) c.assign(obj, obj + n);
  if (rowlb) rl.assign(rowlb, rowlb + m);
  if (rowub) ru.assign(rowub, rowub + m);

  std::vector<int> zeroStart;
  if (start == nullptr) {
    zeroStart.assign(n + 1, 0);
    start = zeroStart.data();
  }
  const int nz = start[numcols];
  static const int emptyIndex[1] = {0};
  static const double emptyValue[1] = {0.0};
  highs_->passModel(numcols, numrows, nz, static_cast<HighsInt>(MatrixFormat::kColwise),
                    static_cast<HighsInt>(sense), -objOffset, c.data(), cl.data(),
                    cu.data(), rl.data(), ru.data(), start,
                    nz > 0 ? index : emptyIndex, nz > 0 ? value : emptyValue);
}

void OsiHiGHSSolverInterface::loadProblem(
    const int numcols, const int numrows, const CoinBigIndex *start,
    const int *index, const double *value, const double *collb,
    const double *colub, const double *obj, const char *rowsen,
    const double *rowrhs, const double *rowrng) {
  const size_t m = static_cast<size_t>(numrows);
  std::vector<double> rl(m, -kHighsInf), ru(m, kHighsInf);
  for (size_t i = 0; i < m; ++i) {
    const char s = rowsen ? rowsen[i] : 'G';
    const double r = rowrhs ? rowrhs[i] : 0.0;
    const double g = rowrng ? rowrng[i] : 0.0;
    senseToBounds(s, r, g, kHighsInf, rl[i], ru[i]);
  }
  loadProblem(numcols, numrows, start, index, value, collb, colub, obj,
              rl.data(), ru.data());
}

void OsiHiGHSSolverInterface::loadProblem(
    const CoinPackedMatrix &matrix, const double *collb, const double *colub,
    const double *obj, const double *rowlb, const double *rowub) {
  CoinPackedMatrix m(matrix);
  if (!m.isColOrdered()) m.reverseOrdering();
  m.removeGaps();
  loadProblem(m.getNumCols(), m.getNumRows(), m.getVectorStarts(), m.getIndices(),
              m.getElements(), collb, colub, obj, rowlb, rowub);
}

void OsiHiGHSSolverInterface::loadProblem(
    const CoinPackedMatrix &matrix, const double *collb, const double *colub,
    const double *obj, const char *rowsen, const double *rowrhs,
    const double *rowrng) {
  CoinPackedMatrix m(matrix);
  if (!m.isColOrdered()) m.reverseOrdering();
  m.removeGaps();
  loadProblem(m.getNumCols(), m.getNumRows(), m.getVectorStarts(), m.getIndices(),
              m.getElements(), collb, colub, obj, rowsen, rowrhs, rowrng);
}

void OsiHiGHSSolverInterface::assignProblem(CoinPackedMatrix *&matrix,
                                            double *&collb, double *&colub,
                                            double *&obj, double *&rowlb,
                                            double *&rowub) {
  loadProblem(*matrix, collb, colub, obj, rowlb, rowub);
  delete matrix;
  delete[] collb;
  delete[] colub;
  delete[] obj;
  delete[] rowlb;
  delete[] rowub;
  matrix = nullptr;
  collb = colub = obj = rowlb = rowub = nullptr;
}

void OsiHiGHSSolverInterface::assignProblem(CoinPackedMatrix *&matrix,
                                            double *&collb, double *&colub,
                                            double *&obj, char *&rowsen,
                                            double *&rowrhs, double *&rowrng) {
  loadProblem(*matrix, collb, colub, obj, rowsen, rowrhs, rowrng);
  delete matrix;
  delete[] collb;
  delete[] colub;
  delete[] obj;
  delete[] rowsen;
  delete[] rowrhs;
  delete[] rowrng;
  matrix = nullptr;
  collb = colub = obj = rowrhs = rowrng = nullptr;
  rowsen = nullptr;
}

// ---------------------------------------------------------------------------
// misc
// ---------------------------------------------------------------------------

void OsiHiGHSSolverInterface::writeMps(const char *filename,
                                       const char *extension,
                                       double /*objSense*/) const {
  OsiHiGHSSolverInterface *self = const_cast<OsiHiGHSSolverInterface *>(this);
  const bool previous = highsHasIntegrality_;
  self->setHiGHSIntegrality(true);
  std::string file(filename);
  if (extension != nullptr && extension[0] != '\0') {
    file += std::string(".") + extension;
  }
  const std::string tmp = file + ".highs_tmp.mps";
  highs_->writeModel(tmp);
  std::remove(file.c_str());
  std::rename(tmp.c_str(), file.c_str());
  self->setHiGHSIntegrality(previous);
}

void OsiHiGHSSolverInterface::applyRowCut(const OsiRowCut &rc) {
  addRow(rc.row(), rc.lb(), rc.ub());
}

void OsiHiGHSSolverInterface::applyColCut(const OsiColCut &cc) {
  const CoinPackedVector &lbs = cc.lbs();
  for (int k = 0; k < lbs.getNumElements(); ++k) {
    setColLower(lbs.getIndices()[k], lbs.getElements()[k]);
  }
  const CoinPackedVector &ubs = cc.ubs();
  for (int k = 0; k < ubs.getNumElements(); ++k) {
    setColUpper(ubs.getIndices()[k], ubs.getElements()[k]);
  }
}

#endif // FMT_WITH_HIGHS
#endif // FMT_WITH_OSI
