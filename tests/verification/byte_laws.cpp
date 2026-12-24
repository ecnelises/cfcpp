// Proof obligations over the exact helper functions used by the VM.
#include "../../src/ir/byte_state.hpp"
using namespace cf::ir::byte_state;

// This normalization covers every live category. Clearing overlapping
// bits of the known mask likewise covers every valid mask pair.
static constexpr State live(Mask code) {
  return code == 0 ? Uninitialized : code == 1 ? Initialized : Erroneous;
}

static constexpr State one_bit(Mask known, Mask indeterminate, Mask bit) {
  return indeterminate & bit ? Uninitialized
         : known & bit       ? Initialized
                             : Erroneous;
}

static constexpr State include_bit(State prior, Mask known, Mask indeterminate,
                                   Mask selected, Mask bit) {
  if (!(selected & bit))
    return prior;
  State next = one_bit(known, indeterminate, bit);
  if (prior == Uninitialized || next == Uninitialized)
    return Uninitialized;
  if (prior == Erroneous || next == Erroneous)
    return Erroneous;
  return Initialized;
}

// The independent definition scans one position at a time. Spell out the
// eight applications to keep the proof in the acyclic integer fragment.
static constexpr State scan(Mask k, Mask i, Mask s, State prior) {
  prior = include_bit(prior, k, i, s, 1);
  prior = include_bit(prior, k, i, s, 2);
  prior = include_bit(prior, k, i, s, 4);
  prior = include_bit(prior, k, i, s, 8);
  prior = include_bit(prior, k, i, s, 16);
  prior = include_bit(prior, k, i, s, 32);
  prior = include_bit(prior, k, i, s, 64);
  return include_bit(prior, k, i, s, 128);
}

extern "C" {
bool byte_deposit(Mask old, Mask data, Mask select, Mask index) {
  Mask bit = 1 << (index & 7);
  Mask expected = (bit & select) ? data : old;
  return (deposit(old, data, select) & bit) == (expected & bit);
}

bool byte_update(Mask k, Mask i, Mask select, Mask code, Mask index) {
  k &= ~i;
  State input = live(code);
  Mask bit = 1 << (index & 7);
  State expected = (select & bit) ? input : one_bit(k, i, bit);
  Mask new_k = update(k, select, input, Initialized);
  Mask new_i = update(i, select, input, Uninitialized);
  return one_bit(new_k, new_i, bit) == expected;
}

bool byte_disjoint(Mask k, Mask i, Mask select, Mask code) {
  k &= ~i;
  State input = live(code);
  Mask new_k = update(k, select, input, Initialized);
  Mask new_i = update(i, select, input, Uninitialized);
  return (new_k & new_i) == 0;
}

bool byte_compression(Mask k, Mask i) {
  k &= ~i;
  State bit = one_bit(k, i, 1);
  Mask all_k = bit == Initialized ? 255 : 0;
  Mask all_i = bit == Uninitialized ? 255 : 0;
  return mixed(k, i) == (k != all_k || i != all_i);
}

bool byte_recover(Mask k, Mask i) {
  k &= ~i;
  if (mixed(k, i))
    return true;
  State tag = observe(k, i, 255);
  return (tag == Initialized ? 255 : 0) == k &&
         (tag == Uninitialized ? 255 : 0) == i;
}

bool byte_observe(Mask k, Mask i, Mask select, Mask code) {
  k &= ~i;
  State prior = live(code);
  return observe(k, i, select, prior) == scan(k, i, select, prior);
}

bool byte_merge(Mask k, Mask i, Mask a, Mask b, Mask code) {
  k &= ~i;
  State prior = live(code);
  return observe(k, i, b, observe(k, i, a, prior)) ==
         observe(k, i, a | b, prior);
}

bool byte_read_after_write(Mask k, Mask i, Mask select, Mask code) {
  k &= ~i;
  State input = live(code);
  Mask new_k = update(k, select, input, Initialized);
  Mask new_i = update(i, select, input, Uninitialized);
  return observe(new_k, new_i, select) == (select ? input : Initialized);
}

bool byte_neighbors(Mask k, Mask i, Mask write, Mask read, Mask code) {
  k &= ~i;
  read &= ~write;
  State input = live(code);
  Mask new_k = update(k, write, input, Initialized);
  Mask new_i = update(i, write, input, Uninitialized);
  return observe(new_k, new_i, read) == observe(k, i, read);
}

bool byte_last_write(Mask old, Mask first, Mask last, Mask selection) {
  return deposit(deposit(old, first, selection), last, selection) ==
         deposit(old, last, selection);
}

bool byte_commute(Mask old, Mask x, Mask y, Mask a, Mask b) {
  a &= ~b;
  return deposit(deposit(old, x, a), y, b) == deposit(deposit(old, y, b), x, a);
}

// Negative controls exercise actual counterexample generation and replay.
bool mutant_overwrite(Mask old, Mask data, Mask select) {
  return deposit(old, data, select) == data;
}
bool mutant_omit_indeterminate(Mask k, Mask i, Mask select) {
  k &= ~i;
  return observe(k, 0, select) == scan(k, i, select, Initialized);
}
bool mutant_whole_byte(Mask k, Mask i, Mask select) {
  k &= ~i;
  return observe(k, i, 255) == scan(k, i, select, Initialized);
}
bool mutant_first_error(Mask k, Mask i, Mask select) {
  k &= ~i;
  return observe(k, i, select, Erroneous) == Erroneous;
}
}
