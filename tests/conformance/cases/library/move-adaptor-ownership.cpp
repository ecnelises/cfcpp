/* cf-test
purpose = "Transfer ownership out of elements using dereference and subscript"
clauses = ["move.iter.elem","unique.ptr"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <memory>
int main() {
  std::unique_ptr<int> a[2];
  a[0] = std::make_unique<int>(41);
  a[1] = std::make_unique<int>(1);
  auto i = std::make_move_iterator(a);
  auto x = *i;
  auto y = i[1];
  return !a[0] && !a[1] ? *x + *y : 0;
}
