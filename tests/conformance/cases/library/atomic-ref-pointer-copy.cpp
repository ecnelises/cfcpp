/* cf-test
purpose = "Preserve pointer identity in a non-copy-constructible atomic_ref value during constant evaluation."
clauses = ["atomics.ref.ops", "atomics.wait", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
struct Word {
  int *p;
  constexpr explicit Word(int *arg) : p(arg) {}
  Word(const Word &) = delete;
  Word(Word &&) = delete;
  Word &operator=(const Word &) = default;
};
static_assert(std::is_trivially_copyable_v<Word>);
constexpr int test() {
  int f = 17, b = 25;
  alignas(std::atomic_ref<Word>::required_alignment) Word w(&f);
  std::atomic_ref<Word> a(w);
  auto old = a.exchange(Word(&b));
  a.wait(Word(&f));
  return *old.p + *a.load().p;
}
static_assert(test() == 42);
int main() { return test(); }
