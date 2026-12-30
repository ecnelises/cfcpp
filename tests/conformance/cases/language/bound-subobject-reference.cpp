/* cf-test
purpose = "Bind a non-const reference to a static base subobject and use it at runtime."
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
constexpr B &b = d;
int main() {
  b.n += 2;
  return d.n;
}
