/* cf-test
purpose = "A dependent invalid new-array bound selects the fallback overload."
clauses = ["expr.prim.req.simple", "expr.new", "temp.constr.atomic"]
mode = "run"
result = 42
hosted = true
*/
template <int N>
  requires requires { new int[N]; }
constexpr int choose() {
  return 20;
}
template <int N> constexpr int choose() { return 22; }
static_assert(choose<0>() == 20 && choose<-1>() == 22);
int main() { return choose<2>() + choose<-2>(); }
