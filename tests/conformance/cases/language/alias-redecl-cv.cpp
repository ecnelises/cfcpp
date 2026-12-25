/* cf-test
purpose = "Alias redeclarations can place cv-qualifiers on either side of a parameter"
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
template<class T> using Ptr = T const * volatile;
template<class U> using Ptr = const U * volatile;
int main() {
  int n = 42;
  Ptr<int> p = &n;
  return *p;
}
