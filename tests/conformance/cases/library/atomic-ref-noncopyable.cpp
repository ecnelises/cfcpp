/* cf-test
purpose = "Pass and return atomic_ref values without copying a trivially copyable record that deletes copy and move construction."
clauses = ["atomics.ref.generic", "atomics.ref.ops", "atomics.wait"]
mode = "run"
result = 42
*/
#include <atomic>
struct Word {
  int n;
  constexpr explicit Word(int value) : n(value) {}
  Word(const Word &) = delete;
  Word(Word &&) = delete;
  Word &operator=(const Word &) = default;
};
static_assert(std::is_trivially_copyable_v<Word>);
static_assert(!std::is_copy_constructible_v<Word>);
static_assert(!std::is_move_constructible_v<Word>);
#if __cplusplus >= 202603L
constexpr
#endif
int test() {
  alignas(std::atomic_ref<Word>::required_alignment) Word word(1);
  std::atomic_ref<Word> a(word);
  auto old = a.exchange(Word(17));
  if (old.n != 1 || a.load().n != 17)
    return 1;
  Word expected(11);
  if (a.compare_exchange_weak(expected, Word(30), std::memory_order_release,
                              std::memory_order_relaxed) ||
      expected.n != 17)
    return 2;
  if (!a.compare_exchange_strong(expected, Word(25), std::memory_order_acq_rel))
    return 3;
  a.wait(Word(17), std::memory_order_acquire);
  if (a.load().n != 25 || (a = Word(42)).n != 42)
    return 4;
  Word bad(4);
  if (a.compare_exchange_weak(bad, Word(11)) || bad.n != 42)
    return 5;
  return a.load().n;
}
#if __cplusplus >= 202603L
static_assert(test() == 42);
#endif
int main() { return test(); }
