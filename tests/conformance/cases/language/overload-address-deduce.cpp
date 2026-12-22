/* cf-test
purpose = "Template parameters can be deduced from the type of the target pointer"
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T f(T n) { return n; }
int main() {
  int (*p)(int) = f;
  return p(42);
}
