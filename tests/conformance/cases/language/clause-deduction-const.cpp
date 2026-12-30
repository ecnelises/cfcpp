/* cf-test
purpose = "Bind a reference to a list whose first element needs construction."
clauses = ["dcl.type.auto.deduct", "dcl.init.ref"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Number {
  int n;
  constexpr Number(int v) : n(v) {}
};
int main() {
  const auto &items = {{17}, Number(25)};
  return items.begin()[0].n + items.begin()[1].n;
}
