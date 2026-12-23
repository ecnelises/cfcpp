/* cf-test
purpose = "Use the element type swap when no iterator overload participates"
clauses = ["iterator.cust.swap"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
namespace user {
struct Box {
  int i;
};
int n;
void swap(Box &a, Box &b) {
  int x = a.i;
  a.i = b.i;
  b.i = x;
  ++n;
}
} // namespace user
int main() {
  user::Box a{3}, b{41};
  std::ranges::iter_swap(&a, &b);
  return b.i == 3 ? a.i + user::n : 0;
}
