/* cf-test
purpose = "Preserve the argument category used to choose a dereference operator"
clauses = ["iterator.cust.move"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
struct T {
  int i = 42;
  int &operator*() & { return i; }
  int operator*() && { return i; }
};
static_assert(std::same_as<decltype(*T{}), int>);
static_assert(
    std::same_as<decltype(std::ranges::iter_move(*static_cast<T *>(nullptr))),
                 int &&>);
static_assert(std::same_as<decltype(std::ranges::iter_move(T{})), int>);
int main() { return std::ranges::iter_move(T{}); }
