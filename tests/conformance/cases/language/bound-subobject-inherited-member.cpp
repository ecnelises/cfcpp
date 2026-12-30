/* cf-test
purpose = "Bind a writable reference to an inherited field and modify it at runtime."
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
constexpr int &n = d.n;
int main() {
  n += 2;
  return d.n;
}
