/* cf-test
purpose = "Dereference the previous object when accessing members through an adapted pointer"
clauses = ["reverse.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct A {
  int value;
};
int main() {
  A a[] = {{1}, {42}};
  std::reverse_iterator r(a + 2);
  return r->value;
}
