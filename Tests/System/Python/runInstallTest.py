# Copyright (c) 2019 Gouvernement du Québec
#
# SPDX-License-Identifier: LiLiQ-R-1.1
# License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt

"""Install the wheel produced by cmake --install and test it outside the build tree.

Usage: runInstallTest.py <wheel directory> <pip target> <expected version>

Exit codes: 0 on success, 77 when the wheel has not been built, and 1 for an invalid wheel.
"""

import os
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path, PurePosixPath

SKIP_RETURN_CODE = 77


def skip(reason: str) -> int:
    print(f"SKIPPED: {reason}", flush=True)
    return SKIP_RETURN_CODE


def fail(reason: str) -> int:
    print(f"ERROR: {reason}", file=sys.stderr, flush=True)
    return 1


def run(command: list, workingDirectory: Path, environment: dict) -> subprocess.CompletedProcess:
    return subprocess.run(
        command,
        cwd=str(workingDirectory),
        env=environment,
        check=False,
        text=True,
    )


def main(arguments: list) -> int:
    if len(arguments) != 3:
        print(
            "Usage: runInstallTest.py <wheel directory> <pip target> <expected version>",
            file=sys.stderr,
        )
        return 2

    wheelDirectory = Path(arguments[0]).resolve()
    pipTarget = Path(arguments[1]).resolve()
    expectedVersion = arguments[2]

    # Every run starts from an empty target. Keep any partial installation only when a later
    # step fails, so that it remains available for diagnosis.
    if pipTarget.exists():
        shutil.rmtree(pipTarget)

    wheels = sorted(wheelDirectory.glob("FMT-*.whl"))

    if not wheels:
        return skip(f"no FMT wheel was produced in {wheelDirectory}")
    if len(wheels) != 1:
        return fail(f"expected exactly one FMT wheel in {wheelDirectory}, found {len(wheels)}")

    wheel = wheels[0]
    try:
        with zipfile.ZipFile(wheel) as archive:
            members = archive.namelist()
            metadataFiles = [
                name for name in members if name.endswith(".dist-info/METADATA")
            ]
            if len(metadataFiles) != 1:
                return fail(
                    f"expected one wheel METADATA file, found {len(metadataFiles)}"
                )
            metadataLines = archive.read(metadataFiles[0]).decode("utf-8").splitlines()
    except (OSError, UnicodeDecodeError, zipfile.BadZipFile) as error:
        return fail(f"cannot read wheel {wheel}: {error}")

    metadata = {}
    for line in metadataLines:
        if ":" in line and not line.startswith((" ", "\\t")):
            key, value = line.split(":", 1)
            metadata.setdefault(key, value.strip())

    if metadata.get("Version") != expectedVersion:
        return fail(
            f"wheel metadata version {metadata.get('Version')!r} does not match "
            f"build version {expectedVersion!r}"
        )
    requiresPython = metadata.get("Requires-Python", "")
    if not requiresPython or "@" in requiresPython:
        return fail(
            f"wheel has missing or unsubstituted Requires-Python metadata: {requiresPython!r}"
        )

    nativeModules = [
        name
        for name in members
        if PurePosixPath(name).name.startswith("FMT")
        and PurePosixPath(name).suffix.lower() in (".pyd", ".so")
    ]
    if not nativeModules:
        return fail(f"wheel {wheel.name} does not contain the FMT native extension")

    wheelBasenames = {PurePosixPath(name).name.lower() for name in members}
    runtimeLibraries = [
        path
        for path in wheelDirectory.iterdir()
        if path.is_file() and path.suffix.lower() in (".dll", ".so")
    ]
    missingLibraries = [
        path.name for path in runtimeLibraries if path.name.lower() not in wheelBasenames
    ]
    if missingLibraries:
        return fail(
            "wheel is missing runtime libraries from the build directory: "
            + ", ".join(sorted(missingLibraries))
        )

    pipEnvironment = os.environ.copy()
    pipEnvironment.pop("PYTHONPATH", None)
    pipCheck = run([sys.executable, "-m", "pip", "--version"], wheelDirectory, pipEnvironment)
    if pipCheck.returncode != 0:
        ensurePip = run([sys.executable, "-m", "ensurepip"], wheelDirectory, pipEnvironment)
        if ensurePip.returncode != 0:
            return fail("pip is unavailable and ensurepip could not install it")

    if pipTarget.exists():
        shutil.rmtree(pipTarget)
    pipTarget.parent.mkdir(parents=True, exist_ok=True)

    install = run(
        [
            sys.executable,
            "-m",
            "pip",
            "install",
            "--no-index",
            "--no-deps",
            "--target",
            str(pipTarget),
            str(wheel),
        ],
        wheelDirectory,
        pipEnvironment,
    )
    if install.returncode != 0:
        return fail(f"pip could not install {wheel.name}")

    # A separate process starts outside bin/ with no inherited PYTHONPATH. This prevents the
    # in-tree FMT.pyd or the globally installed wheel from satisfying the import by accident.
    checkCode = r"""
from pathlib import Path
import sys

target = Path(sys.argv[1]).resolve()
expected = tuple(int(part) for part in sys.argv[2].split(".")[:3])

import FMT
from FMT import Core, Models, Parser, Version

moduleFile = Path(FMT.__file__).resolve()
try:
    moduleFile.relative_to(target)
except ValueError:
    raise AssertionError(f"FMT was imported from {moduleFile}, not from {target}")

version = Version.FMTversion
actual = (version.getmajor(), version.getminor(), version.getpatch())
if actual != expected:
    raise AssertionError(f"FMT version {actual} does not match build version {expected}")

assert Core.FMTmask() is not None
assert Models.FMTmodel() is not None
assert Parser.FMTmodelparser() is not None

print(f"Installed FMT: {moduleFile}")
print(f"FMT version: {version.getversion()}")
print("Core, Models and Parser initialization passed.")
"""
    childEnvironment = os.environ.copy()
    childEnvironment.pop("PYTHONPATH", None)
    childEnvironment["PYTHONPATH"] = str(pipTarget)
    childEnvironment["PYTHONDONTWRITEBYTECODE"] = "1"
    neutralDirectory = pipTarget.parent
    neutralDirectory.mkdir(parents=True, exist_ok=True)
    check = run(
        [sys.executable, "-c", checkCode, str(pipTarget), expectedVersion],
        neutralDirectory,
        childEnvironment,
    )
    if check.returncode != 0:
        return fail("the installed wheel could not import or initialize FMT")

    shutil.rmtree(pipTarget)
    print(f"Wheel installation test passed: {wheel.name}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
