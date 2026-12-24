# Linux public test suite

The full Ubuntu 24.04 validation is run with:

```bash
python3 -m venv .venv
.venv/bin/python -m pip install --upgrade pip
export Python_EXECUTABLE="$PWD/.venv/bin/python"
export PATH="$PWD/.venv/bin:$PATH"
./tools/build/linux-test.sh full
```

The `linux-gcc-full` configure preset enables GDAL, OSI and the native Python
module. Unlike the four lightweight Linux C++ profiles, this build compiles all
available targets. CTest discovery is saved as JSON before execution; the
inventory check requires the `unit`, `integration`, `system`, `cpp`,
`performance` and `python` labels, and at least one `System.Python.*` test.
The full public CTest preset runs serially so performance checks and tests that
share resources are not run concurrently.

## Explicit platform exclusions

- Tests whose names contain `T:/` use private local models and are excluded
  from the public Linux suite, as they are from the public MSVC suite.
- Excel/COM system tests are Windows-only. The `FMTExcelWrapper` target is
  created only by the Windows build, so those tests are not registered on
  Ubuntu.
- R package tests remain in the dedicated Rtools validation workflow. The
  Ubuntu full-suite job validates the native Python module instead.

ONNX Runtime remains covered by the dedicated Linux ONNX job. HiGHS remains
optional and is validated by the separate optional-HiGHS workflow; it is not
made a required dependency of the base Linux build.
