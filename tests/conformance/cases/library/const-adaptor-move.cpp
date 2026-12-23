/* cf-test
purpose = "Cast the underlying move result to a read-only rvalue reference"
clauses = ["const.iterators.ops"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
int main() {
  int n = 42;
  auto i = std::make_const_iterator(&n);
  const int &&x = std::ranges::iter_move(i);
  return &x == &n ? x : 0;
}
