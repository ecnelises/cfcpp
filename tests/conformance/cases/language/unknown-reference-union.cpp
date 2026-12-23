/* cf-test
purpose = "Bind an unknown union subobject without inspecting its stored value."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
union U {
  int i;
  int j;
};
constexpr int ignored(const int &) { return 42; }
void f(U &u) { static_assert(ignored(u.j) == 42); }
int main() {
  U u{1};
  f(u);
  return ignored(u.i);
}
