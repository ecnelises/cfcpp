/* cf-test
purpose = "The template overload wins when the non-template function type does not match"
clauses = ["over.over"]
mode = "run"
result = 42
*/
template <class T> int f(T x) { return 42; }
int f(int n) { return 0; }
int main() {
  int (*p)(long) = f;
  return p(1);
}
