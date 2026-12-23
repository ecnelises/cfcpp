/* cf-test
purpose = "Prefer the initializer list constructor for a reference result object"
clauses = ["dcl.init.list","dcl.init.ref","over.match.list"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
struct X {
  int n;
  X(int) : n(0) {}
  X(std::initializer_list<int> il) : n(*il.begin()) {}
};
int main() {
  const X &x{42};
  return x.n;
}
