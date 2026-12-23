#!/usr/bin/env python3
"""Check Bessel functions with MPFR and independent high-precision defining series."""
import ctypes as ct
from decimal import Decimal, getcontext, localcontext
import math
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

from elementary_diff import arguments, bits, encode, number, ordinal
from special_diff import Real, Reference
from trig_diff import circular, pi

FIELDS = ("J", "Y", "I", "K", "j", "y")
D = Decimal
HALF = D(".5")


class BesselReference(Reference):
    def __init__(self):
        super().__init__()
        lib = self.lib
        if not hasattr(lib, "mpfr_sinpi"):
            raise RuntimeError("the Bessel oracle needs MPFR 4.2 or later")
        ptr = ct.POINTER(Real)
        for name in ("mpfr_jn", "mpfr_yn"):
            getattr(lib, name).argtypes = [ptr, ct.c_long, ptr, ct.c_int]
        for name in ("mpfr_gamma", "mpfr_sinpi", "mpfr_cospi"):
            getattr(lib, name).argtypes = [ptr, ptr, ct.c_int]
        lib.mpfr_const_euler.argtypes = [ptr, ct.c_int]
        lib.mpfr_set_prec.argtypes = [ptr, ct.c_long]
        lib.mpfr_set_prec.restype = None
        lib.mpfr_get_str.argtypes = [ct.c_char_p, ct.POINTER(ct.c_long), ct.c_int,
                                     ct.c_size_t, ptr, ct.c_int]
        lib.mpfr_get_str.restype = ct.c_char_p

    def integer(self, function, n, x):
        out, arg, _ = self.values
        self.lib.mpfr_set_d(arg, x, 0)
        function(out, n, arg, 0)
        return self.lib.mpfr_get_d(out, 0)

    def decimal(self, function, x=None):
        out, arg, _ = self.large
        precision = getcontext().prec
        self.lib.mpfr_set_prec(out, 4*precision)
        if x is None:
            function(out, 0)
        else:
            self.lib.mpfr_set_d(arg, x, 0)
            function(out, arg, 0)
        exponent = ct.c_long()
        digits = ct.create_string_buffer(precision + 4)
        self.lib.mpfr_get_str(digits, ct.byref(exponent), 10, precision, out, 0)
        return D(digits.value.decode()).scaleb(exponent.value - precision)

    def reference(self, trial, circle, gamma):
        order, arg, n = trial
        x, nu = D(arg), D(order)
        integer = int(order) == order
        if integer:
            j = self.integer(self.lib.mpfr_jn, int(order), arg)
            y = self.integer(self.lib.mpfr_yn, int(order), arg)
        if arg > 800:
            # At these arguments the two modified functions are already
            # outside the binary64 range for every tested order.
            s, c = circular(x, circle / 2)
            a, b, u, v = s, s/x-c, -c, -c/x-s
            for k in range(1, n+1):
                a, b = b, (2*k+1)*b/x-a
                u, v = v, (2*k+1)*v/x-u
            return j, y, math.inf, 0., a/x, u/x

        t = x/2
        if integer:
            nu = abs(nu)
            factor = t**int(nu) / math.factorial(int(nu))
        else:
            g = self.decimal(self.lib.mpfr_gamma, order)
            sine = self.decimal(self.lib.mpfr_sinpi, order)
            cosine = self.decimal(self.lib.mpfr_cospi, order)
            power = t**nu
            factor = power/(nu*g)
            other = g*sine/(circle*power)
        jp, i = defining_series(nu, t, factor)
        if integer:
            k = modified_integer(int(nu), t, gamma)
        else:
            jm, im = defining_series(-nu, t, other)
            j = jp
            y = (jp*cosine - jm) / sine
            k = (im-i)*circle/(2*sine)

        # The half-order gamma factors reduce to odd factorials.
        factorial = math.prod(range(1, 2*n, 2))
        sj = defining_series(n + HALF, t, x**n / (factorial * (2*n+1)))[0]
        sy = defining_series(-n - HALF, t, -factorial / x**(n+1))[0]
        return j, y, i, k, sj, sy


def defining_series(order, t, start):
    square = t*t
    term = positive = alternating = start
    stop = D(1).scaleb(12 - getcontext().prec)
    for k in range(1, 4096):
        term *= square/(k*(k+order))
        positive += term
        alternating += -term if k % 2 else term
        if k > -order and abs(term) <= stop*abs(positive):
            return alternating, positive
    raise ArithmeticError("Bessel reference series failed to converge")


def modified_integer(n, t, gamma):
    # The harmonic-number expansion for K0 and its derivative give
    # starting values for the integer-order recurrence.
    square = t*t
    offset = -gamma-t.ln()
    value = offset
    term = derivative = D(1)
    stop = D(1).scaleb(12 - getcontext().prec)
    for k in range(1, 4096):
        term *= square/(k*k)
        offset += D(1)/k
        value += term*offset
        derivative += term*(1-2*k*offset)
        if abs(term) < stop:
            break
    else:
        raise ArithmeticError("K0 reference series failed to converge")
    a, b = value, derivative/(2*t)
    for k in range(1, n+1):
        a, b = b, a + k*b/t
    return a


def cases(seed, count):
    rng = random.Random(seed)
    for n in (0, 1, 2, 12, 40, 100, 127):
        for x in (2.**-1074, 2.**-500, 2.**-50, .25, 1., 2., 5., 20., 23.99,
                  24., 32., 100., 130., 1000., 2.**52, 2.**1023):
            yield n, x, n
    for order in (2.**-50, .25, .5, .9, math.nextafter(1., 0.), math.nextafter(1., 2.),
                  1.5, 2.25, 12.125, 99.5, 127.99):
        for x in (2.**-1074, 2.**-80, .125, .99, 1., 4., 8., 23.99, 24., 40., 127.):
            yield order, x, int(order)
    for order in (0., .5, 127., 127.75):
        for x in (711., 720., 743.):
            yield order, x, int(order)
    for n in (-.25, -.5, -.999, -1., -1.5, -2.25, -12., -35.75, -127.5):
        for x in (.125, .5, 1., 7., 18., 24., 128.):
            yield n, x, int(-n)
    yield 87.91994439876459, 6.619867154021486e-38, 87
    for i in range(count):
        n = rng.randrange(128)
        order = rng.choice((n, n + .5, n + rng.random(), math.nextafter(float(n or 1), 0.)))
        x = rng.uniform(.01, 160)
        if i % 3 == 0:
            x = rng.uniform(.01, 24.)
        elif i % 3 == 1:
            x = 2.**rng.uniform(-1074, 0)
        yield (-order if i % 5 == 0 else order), x, n


def main():
    args = arguments(__doc__, max_ulp=8)
    trials = list(cases(args.seed, args.count))
    expected = []
    with BesselReference() as ref, localcontext() as ctx:
        ctx.prec = 900
        circle = pi()
        gamma = ref.decimal(ref.lib.mpfr_const_euler)
        for trial in trials:
            # The cancellation in I(-nu)-I(nu) costs about 2*x/log(10)
            # decimal places. Preserve extra digits near integer orders.
            ctx.prec = 100 + int(0.9*trial[1]) if trial[1] <= 800 else 480
            expected.append(tuple(bits(float(v)) for v in ref.reference(trial, circle, gamma)))

    worst = dict.fromkeys(FIELDS, 0.)
    failures = {}
    with TemporaryDirectory() as tmp:
        exe = Path(tmp) / "probe"
        source = Path(__file__).with_name("bessel-oracle.cpp")
        for level in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++26", level, source, "-o", exe],
                           check=True, timeout=90)
            rows = subprocess.check_output([exe], input=encode(trials), text=True, timeout=120)
            for trial, line, ref in zip(trials, rows.splitlines(), expected, strict=True):
                nu, x, n = trial
                for field, raw, want in zip(FIELDS, line.split(), ref, strict=True):
                    got = int(raw, 16)
                    if got == want:
                        continue
                    a, b = number(got), number(want)
                    distance = abs(ordinal(got) - ordinal(want))
                    # Near an oscillatory zero measure spacing at the
                    # amplitude, so the test remains meaningful at roots.
                    if not math.isfinite(a) or not math.isfinite(b):
                        distance = math.inf
                    elif field in ("J", "Y") and x > max(abs(nu), 1):
                        distance = min(distance, abs(a-b)/math.ulp(1/math.sqrt(x)))
                    elif field in ("j", "y") and x > max(n, 1):
                        distance = min(distance, abs(a-b)/math.ulp(1/x))
                    worst[field] = max(worst[field], distance)
                    if distance > args.max_ulp:
                        failures[field] = failures.get(field, 0) + 1
                        if failures[field] <= 4:
                            print(level, field, trial, a, b, distance)
    print(f"seed={args.seed} cases={len(trials)} levels=2 max_steps={worst} failures={failures}")
    return int(bool(failures))


if __name__ == "__main__":
    raise SystemExit(main())
