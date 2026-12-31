/* cf-test
purpose = "Perform a converted compound assignment in constant evaluation."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct V {
  int x;
  constexpr operator int &() { return x; }
};
constexpr int f() {
  V v{40};
  v += 2;
  return v.x;
}
static_assert(f() == 42);
int main() { return f(); }
