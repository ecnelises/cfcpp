/* cf-test
purpose = "Bind a const reference to an inherited field of a writable static object."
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
constexpr const int &n = d.n;
int main() { return n + 2; }
