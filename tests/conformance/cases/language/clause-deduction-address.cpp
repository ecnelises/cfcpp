/* cf-test
purpose = "Resolve an overloaded address following a unique address."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "run"
result = 42
*/
#include <initializer_list>
int call(int n) { return n + 1; }
int call(int, int) { return 0; }
int one(int n) { return n + 1; }
int main() {
  auto values = {&one, &call};
  return values.begin()[1](41);
}
