#!/usr/bin/env python3
"""Compare special functions to host MPFR in round-to-nearest mode."""
import ctypes as ct
from ctypes.util import find_library
import math
import random

from elementary_diff import arguments, bits, compare, number

FIELDS = ("beta", "expint", "riemann_zeta")


class Real(ct.Structure):
    # The public __mpfr_struct layout for the LP64 libmpfr.so.6 ABI.
    _fields_ = [("precision", ct.c_long), ("sign", ct.c_int),
                ("exponent", ct.c_long), ("limbs", ct.c_void_p)]


class Reference:
    def __init__(self):
        path = find_library("mpfr")
        if ct.sizeof(ct.c_long) != 8 or not path or not path.endswith(".so.6"):
            raise RuntimeError("special-diff needs an LP64 host with libmpfr.so.6")
        lib = ct.CDLL(path)
        ptr = ct.POINTER(Real)
        self.values = [Real() for _ in range(3)]
        self.large = [Real() for _ in range(3)]
        self.lib = lib
        lib.mpfr_init2.argtypes = [ptr, ct.c_long]
        lib.mpfr_init2.restype = None
        lib.mpfr_clear.argtypes = [ptr]
        lib.mpfr_clear.restype = None
        lib.mpfr_set_d.argtypes = [ptr, ct.c_double, ct.c_int]
        lib.mpfr_get_d.argtypes = [ptr, ct.c_int]
        lib.mpfr_get_d.restype = ct.c_double
        lib.mpfr_beta.argtypes = [ptr, ptr, ptr, ct.c_int]
        for name in ("mpfr_eint", "mpfr_zeta", "mpfr_lngamma", "mpfr_exp"):
            getattr(lib, name).argtypes = [ptr, ptr, ct.c_int]
        for name in ("mpfr_add", "mpfr_sub"):
            getattr(lib, name).argtypes = [ptr, ptr, ptr, ct.c_int]

    def __enter__(self):
        for v in self.values:
            self.lib.mpfr_init2(v, 192)
        for v in self.large:
            self.lib.mpfr_init2(v, 1280)
        return self

    def __exit__(self, *unused):
        for v in self.values + self.large:
            self.lib.mpfr_clear(v)

    def evaluate(self, function, *values):
        out, *operands = self.values
        for v, x in zip(operands, values):
            self.lib.mpfr_set_d(v, x, 0)
        function(out, *operands[:len(values)], 0)
        return bits(self.lib.mpfr_get_d(out, 0))

    def beta(self, x, y):
        if max(x, y) < 2.**20:
            return self.evaluate(self.lib.mpfr_beta, x, y)
        # The gamma factors in mpfr_beta can exceed MPFR's exponent
        # range. Subtract log-gamma values with enough precision for
        # cancellation even when the larger argument is near 2^1024.
        a, b, c = self.large
        lib = self.lib
        lib.mpfr_set_d(a, x, 0)
        lib.mpfr_set_d(b, y, 0)
        lib.mpfr_add(c, a, b, 0)
        for v in self.large:
            lib.mpfr_lngamma(v, v, 0)
        lib.mpfr_add(a, a, b, 0)
        lib.mpfr_sub(a, a, c, 0)
        lib.mpfr_exp(a, a, 0)
        return bits(lib.mpfr_get_d(a, 0))

    def reference(self, trial):
        x, y, z = trial
        return (self.beta(x, y),
                self.evaluate(self.lib.mpfr_eint, z),
                self.evaluate(self.lib.mpfr_zeta, z))


def cases(seed, count):
    rng = random.Random(seed)
    for t in (-746., -738., -300., -260., -24., -5., -4., -2., -.5, 0.,
              .3725074107813666, .5, 1., 2., 46., 53., 54., 709., 716., 717.):
        for z in (math.nextafter(t, -math.inf), t, math.nextafter(t, math.inf)):
            if z != 1:
                yield abs(z) or .5, 1.5, z
    for n in range(2, 300, 2):
        for z in (math.nextafter(-n, math.inf), -float(n), math.nextafter(-n, -math.inf)):
            yield float(n), float(n + 1), z
    for a in (2.**-1074, 2.**-1022, 2.**-54, .5, 1., 2., 11.5, 12., 500., 550.):
        for b in (2.**-1022, .5, 1., 11., 12., 500., 2.**20 - 1., 2.**20, 2.**1000):
            yield a, b, .25
    for i in range(count):
        x = rng.uniform(.001, 32)
        y = rng.uniform(.001, 600)
        z = rng.uniform(-.75, 1.75)
        if i % 4 == 1:
            y = number(rng.randrange(1, 0x7ff0000000000000))
            z = rng.uniform(-280, 55)
        elif i % 4 == 2:
            x = rng.uniform(0, 550)
            z = rng.uniform(-746, 717)
        elif i % 4 == 3:
            x = number(rng.randrange(1, 0x3ff0000000000000))
            z = rng.uniform(-4, 46)
        if z != 1:
            yield x, y, z


def main():
    args = arguments(__doc__, max_ulp=3)
    trials = list(cases(args.seed, args.count))
    with Reference() as oracle:
        expected = [oracle.reference(t) for t in trials]
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_SPECIAL")


if __name__ == "__main__":
    raise SystemExit(main())
