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

Distributions, `generate_canonical`, `random_device`, and complete
constraint and stream coverage remain open.
