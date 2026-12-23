/* cf-test
purpose = "A completion constructor can propagate an exception during the move from the supplied function."
clauses = ["thread.barrier.class"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
struct F {
  F() = default;
  F(F &&) { throw 42; }
  void operator()() noexcept {}
};
int main() {
  try {
    std::barrier b(1, F{});
  } catch (int n) {
    return n;
  }
  return 1;
}
