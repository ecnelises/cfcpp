/* cf-test
purpose = "Call terminate if construction throws under the sequenced policy."
clauses = ["algorithms.parallel.exceptions", "uninitialized.fill", "except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
#include <exception>
#include <execution>
#include <memory>
struct Throws {
  Throws(int) { throw 7; }
};
void done() { std::_Exit(42); }
int main() {
  std::set_terminate(done);
  auto p = std::allocator<Throws>{}.allocate(2);
  try {
    std::uninitialized_fill_n(std::execution::seq, p, 2, 3);
  } catch (...) {
    return 1;
  }
  return 2;
}
