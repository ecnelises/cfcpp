/* cf-test
purpose = "A constant array bound is more specialized than a deduced bound."
clauses = ["temp.func.order","temp.deduct.partial"]
mode = "run"
result = 42
*/
template <class T, unsigned N> int score(T (&a)[N]) { return 1; }
template <class T> int score(T (&a)[2]) { return 42; }
int main() {
  int a[2];
  return score(a);
}
