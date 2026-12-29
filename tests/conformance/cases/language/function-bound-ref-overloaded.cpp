/* cf-test
purpose = "Select the matching function template from an overload set."
clauses = ["over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x; }
int f(double) { return 0; }
int main() {
  int (&r)(int) = f;
  return r(42);
}
