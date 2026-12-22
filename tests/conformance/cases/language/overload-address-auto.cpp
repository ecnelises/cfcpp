/* cf-test
purpose = "A complete template-id supplies a function type in the absence of a target"
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T f(T n) { return n; }
int main() {
  auto p = &f<int>;
  return p(42);
}
