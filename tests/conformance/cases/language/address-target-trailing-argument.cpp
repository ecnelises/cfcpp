/* cf-test
purpose = "Deduce an independent trailing return type after a nonempty parameter list."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class R> auto f(int x) -> R { return R(x); }
int main() {
  double (*p)(int) = &f;
  return int(p(42));
}
