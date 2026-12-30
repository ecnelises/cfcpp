/* cf-test
purpose = "Apply a base member pointer to a derived object without reading its value."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  int extra;
};
D d{{40}, 2};
constexpr int B::*p = &B::n;
constexpr const int &n = d.*p;
int main() { return n + 2; }
