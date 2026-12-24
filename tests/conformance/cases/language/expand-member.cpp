/* cf-test
purpose = "Preserve the enclosing implicit object"
clauses = ["stmt.expand", "class.mfct.non.static"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
struct S {
  int n;
  int f() {
    template for (auto x : {10, 12}) { n += x; }
    return n;
  }
};
int main() { return S{20}.f(); }
