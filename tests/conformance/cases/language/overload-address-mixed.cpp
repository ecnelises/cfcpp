/* cf-test
purpose = "A non-template with matching type is preferred unless a template-id is written"
clauses = ["over.over"]
mode = "run"
result = 42
*/
template <class T> int f(T x) { return 0; }
int f(int n) { return n; }
int main() {
  int (*p)(int) = f;
  int (*q)(int) = &f<int>;
  return p(42) + q(1);
}
