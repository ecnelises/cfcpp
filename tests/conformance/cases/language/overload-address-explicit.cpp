/* cf-test
purpose = "An explicit template-id can initialize a function pointer"
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> T f(T n) { return n; }
int main() {
  int (*p)(int) = &f<int>;
  return p(42);
}
