# Random number generation

The target library implements deterministic engines and adaptors in
[`<random>`](../lib/c++/include/random). The implementation uses the same
integer operations in the VM and the native backends. It has no dependency
on host C++ random number facilities. The implementation-defined
`default_random_engine` is `minstd_rand0`.

## State and transitions

* [Linear congruential engines](https://timsong-cpp.github.io/cppwp/n4950/rand.eng.lcong)
  use a widened product for 32-bit parameters and reduced addition for
  products too wide for a 64-bit integer. A modulus parameter of zero
  selects unsigned wraparound. Discarding steps composes affine maps by
  squaring, so it also works with composite moduli and nonzero increments.
* Mersenne Twister and subtract-with-carry engines keep their previous
  words in a circular buffer. Equality and stream output visit the words
  in logical order. Restoring the state can therefore start at slot zero.
* [Seed sequence mixing](https://timsong-cpp.github.io/cppwp/n4950/rand.util.seedseq)
  uses 32-bit arithmetic even for wider output elements. The order of
  updates matters for short sequences where multiple indices coincide.
* Discard-block engines retain the number of outputs used from the current
  block. Independent-bit engines reject incomplete groups. Shuffle-order
  engines compute the table index with integer arithmetic, including for
  generators whose range has exactly 2^64 values.
* In C++26, [Philox](https://timsong-cpp.github.io/cppwp/n5050/rand.eng.philox)
  accepts two or four words. The first word passed to `set_counter` is the
  most significant. Discard skips complete blocks by adding to the counter.
  Extraction reconstructs any unfinished block from the preceding counter
  and the key. The 64-bit variants use four 32-bit partial products.

Stream extraction reads into a copy and commits only after reading the
entire representation. The [stream test](../tests/conformance/cases/library/random-stream.cpp)
checks a truncated input, non-default formatting and continuation from
the restored state.

## Verification

~~~sh
python3 tests/run.py build/bin Source.test_random_engines
make conformance TEST_FLAGS='--filter "/random-" --strict'
~~~

The [native test](../tests/programs/random_engines.cpp) iterates each of the
nine predefined C++20 engines, compares against a separate engine advanced
by `discard`, and checks output 10,000 against
[rand.predef](https://timsong-cpp.github.io/cppwp/n4950/rand.predef) at
both optimization levels. The C++26 clause tests check both additional
[Philox values](https://timsong-cpp.github.io/cppwp/n5050/rand.predef).
Short seeded sequences and seed mixing digests were independently generated
with GCC 14 and libstdc++. These tests check deterministic results and
state transitions, without making claims about statistical quality.

## Uniform distributions

The integer distribution draws the minimum number of independent bits
needed to represent the inclusive interval, rejecting offsets above the
upper bound. Unsigned subtraction represents the distance even for an
interval spanning both extrema of a signed type. Real distributions
exclude the upper endpoint even when rounding would otherwise produce it.
Bernoulli trials use a canonical double. Parameter overrides affect one
call, and extraction preserves the previous parameters on failure.

For C++20 and C++23, [generate_canonical](https://timsong-cpp.github.io/cppwp/n4950/rand.util.canonical)
accumulates the digits in the requested floating type. C++26 uses
[equal-sized integer groups](https://timsong-cpp.github.io/cppwp/n5050/rand.util.canonical)
and rejects the excess. Only the final radix multiplication can exceed
64 bits. The product is split into two words, with division performed
before conversion to floating point.

Run `make random-exact RANDOM_FLAGS='--count 128'` to compare the native
results at both optimization levels against the [Python integer model](../tests/random_exact.py).
It checks the binary64 representation and generator call count for 15
radices and five precision requests. It also checks large Philox skips
with nine word widths, including widths on both sides of 32 bits.

## Continuous and count distributions

The normal and lognormal samplers use the polar transform. The saved
second variate has zero location and unit scale, so a parameter override
can reuse it. Stream output includes the spare value if present. The
[continuation test](../tests/conformance/cases/library/random-normal-stream.cpp)
compares subsequent samples and engine state after restoring a half-used
pair.

The gamma sampler uses rejection sampling with a shape adjustment below
one. Chi-squared, Student's t and Fisher's F use gamma variates. The
Cauchy sampler uses the slope of a random direction. Exponential,
Weibull and extreme-value sampling use logarithmic transformations.
The [elementary functions](math.md) run in the target library.

For large trial counts, the binomial sampler partitions uniform points
at a beta-distributed order statistic. It counts points in one partition
and continues in the other. For a large Poisson mean, the waiting time
until event number k is gamma-distributed. Conditional on this event
occurring after the observation interval, the number of earlier events
in the interval has a binomial law. Negative binomial sampling uses a
gamma mixture of Poisson laws with a direct geometric path for one
success. Unrepresentable counts saturate at the result type's maximum.

## Weighted sampling

Discrete and piecewise distributions use binary search on cumulative
probabilities. The first cumulative probability strictly above the draw
selects the outcome. This also skips zero-probability intervals for a
draw of zero. The [piecewise constant](https://timsong-cpp.github.io/cppwp/n4950/rand.dist.samp.pconst)
weights give probability masses, so the density divides by interval
width. The [piecewise linear](https://timsong-cpp.github.io/cppwp/n4950/rand.dist.samp.plinear)
weights give relative heights. Trapezoid areas determine the interval,
and inverting its quadratic cumulative function gives the sample.
Serialization retains the original weights to reproduce normalization.

Run `python3 tests/run.py build/bin Source.test_random_moments` to sample
23 fixed-seed parameter sets at both optimization levels in C++20 and
C++26. The [test](../tests/programs/random_moments.cpp) checks 16,384
draws per set against theoretical moments or the middle half of the
Cauchy law. These checks can detect sampling errors without requiring
agreement on a particular sequence. They provide limited coverage of
tail behavior, extreme scale ratios and floating-point rounding.

## Device and C generator

The default [random device](https://timsong-cpp.github.io/cppwp/n4950/rand.device)
token is `"default"`. The empty string selects the same device. Any other
token throws `runtime_error`. Each call requests a word from the platform.
A reported failure throws `runtime_error`. There is no independent entropy
estimate, so `entropy()` reports zero.

| Target | Source |
| --- | --- |
| Linux | [getentropy](https://man7.org/linux/man-pages/man3/getentropy.3.html) |
| Darwin | [arc4random](https://developer.apple.com/library/archive/documentation/System/Conceptual/ManPages_iPhoneOS/man3/arc4random.3.html) |
| Windows | [rand_s](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/rand-s) |
| VM | Host `getentropy` followed by a checked write to guest memory |

The Darwin and Windows [execution models](../tests/runtime_model.py) use
host random bytes to exercise the two C calling conventions. These runs
check imports and transfer of the result. The [device test](../tests/conformance/cases/library/random-device.cpp)
allows repeated values and seeds an engine from a device word.

The separate C interface uses the target C runtime on native platforms.
`RAND_MAX` is 32767 on Windows and 2147483647 on the other targets.
The VM starts each program with seed one and keeps its own generator
state. The [repeatability test](../tests/conformance/cases/library/random-c.cpp)
checks both the initial seed and reseeding without depending on a specific
portable sequence.

Full constraint diagnostics, all stream formatting cases and statistical
quality across the entire parameter space remain open.
