/* cf-test
purpose = "A class conversion to a reference supplies the lvalue arm without a copy"
clauses = ["expr.cond","class.conv.fct"]
mode = "run"
result = 42
*/
struct Ref {
  int *p;
  constexpr operator int &() const { return *p; }
};
constexpr int run() {
  int x = 21, y = 7;
  (true ? Ref{&x} : y) *= 2;
  return x;
}
static_assert(run() == 42);
int main() { return run(); }
