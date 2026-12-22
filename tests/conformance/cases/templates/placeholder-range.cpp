/* cf-test
purpose = "A range declaration applies its constraint to the dereferenced iterator type"
clauses = ["dcl.spec.auto","stmt.ranged"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  int a[2] = {12, 30};
  int s = 0;
  for (std::integral auto &i : a)
    s += i;
  return s;
}
