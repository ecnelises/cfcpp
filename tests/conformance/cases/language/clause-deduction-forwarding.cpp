/* cf-test
purpose = "Bind an auto rvalue reference to a deduced list of aggregates."
clauses = ["dcl.type.auto.deduct", "dcl.init.ref"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Pair {
  int a, b;
};
int main() {
  auto &&items = {{7, 8}, Pair{13, 14}};
  int sum = 0;
  for (auto p : items)
    sum += p.a + p.b;
  return sum;
}
