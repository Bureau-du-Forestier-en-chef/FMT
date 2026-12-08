// Copyright (c) 2019 Gouvernement du Québec
// SPDX-License-Identifier: LiLiQ-R-1.1
// License-Filename: LICENSES/EN/LiLiQ-R11unicode.txt

using System;

namespace FMTExcel.Tests
{
    internal static class OptionalTests
    {
        private static void Assert(bool condition, string message)
        {
            if (!condition) throw new InvalidOperationException(message);
        }

        private static int Main()
        {
            Assert(Optional.Check(true, false), "A supplied true value must be kept.");
            Assert(!Optional.Check(false, true), "A supplied false value must be kept.");
            Assert(Optional.Check("value", "fallback") == "value", "A supplied string must be kept.");
            Assert(Optional.Check(42, "fallback") == "fallback", "Unsupported values must use the string fallback.");
            Assert(!Optional.Check(42, false), "Unsupported values must use the boolean fallback.");
            return 0;
        }
    }
}
