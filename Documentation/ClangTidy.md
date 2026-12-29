# Clang-Tidy

## CI toolchain

The Clang-Tidy workflow runs on Windows Server 2022 and installs LLVM **20.1.8** with
`KyleMayes/install-llvm-action`. The version is pinned in
`.github/workflows/ci-clang-tidy.yml`; the workflow prints `clang-tidy --version`
and lists the selected checks before configuring the project.

FMT remains a C++17 project. Adding a diagnostic must not raise the language
standard or require a different compiler toolchain.

## Enabled checks

The normal configuration keeps the existing `bugprone-*` baseline and the
existing selected `modernize-*` checks. It additionally enables:

| Check | Reason |
| --- | --- |
| `performance-move-const-arg` | Finds moves that cannot move because the source is const. |
| `performance-for-range-copy` | Finds avoidable copies in range-based loops. |
| `performance-unnecessary-copy-initialization` | Finds local copies that can safely be references. |
| `readability-container-size-empty` | Prefers `empty()` to comparing a container size with zero. |
| `readability-redundant-string-cstr` | Finds redundant `c_str()` calls where a string is accepted. |
| `misc-include-cleaner` | Evaluated in this PR, but not enabled by default; see the findings below. |

These checks are intentionally diagnostic: the CI does not enable
`WarningsAsErrors`, and findings are reviewed before source changes are made.

## Include-cleaner review policy

`misc-include-cleaner` was tested on the full Clang-Tidy CI run for this PR.
It produced **3,311 diagnostics** across the processed translation units,
including both unused-include reports and missing-direct-include reports. The
volume is too high for a useful default CI signal without a separate triage
pass. It is therefore deliberately not enabled in the normal `.clang-tidy`
configuration. The CI still verifies that the pinned LLVM toolchain provides
the check, so it can be run selectively during future include-cleanup work.

Its output is not an instruction to delete every reported include.

Before removing an include, verify whether it is required by:
- a public header's transitive interface;
- templates or macros instantiated in another translation unit;
- generated sources or generated headers;
- optional dependencies or platform-specific compilation paths.

Missing direct includes and unused includes are separate findings. Any future
trial should first be restricted to a small set of translation units and each
candidate checked against public headers, templates, macros, generated sources,
optional dependencies, and platform-specific compilation paths. Then build the
affected targets and run their relevant tests on Windows and Linux. No
repository-wide include cleanup is part of this change.

## Checks deliberately not enabled

The following candidates remain disabled pending evidence that they produce
useful findings with limited churn:

- `performance-inefficient-string-concatenation`: may flag intentional
  incremental string construction and needs case-by-case performance evidence.
- `performance-unnecessary-value-param`: changing parameter passing can
  affect API shape and overload resolution.
- `readability-const-return-type`: largely stylistic and can create broad
  declaration churn.
- `clang-analyzer-*`: potentially valuable, but should be evaluated as a
  separate pass because its runtime and diagnostic volume have not yet been measured for FMT.

The existing exclusions in `.clang-tidy` remain in place. In particular,
style-only modernization checks and checks that encourage newer-than-C++17
constructs are not enabled.
