/* cf-test
purpose = "Keep a prvalue dereference result without introducing a dangling reference"
clauses = ["iterator.cust.move"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
struct It {
  int operator*() const { return 42; }
};
static_assert(std::same_as<std::iter_rvalue_reference_t<It>, int>);
static_assert(!noexcept(std::ranges::iter_move(It{})));
int main() { return std::ranges::iter_move(It{}); }
