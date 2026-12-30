/* cf-test
purpose = "Use an alias template as the declared type."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> using Y = X;
template<class T> constexpr Y<T> x;
int main() { return x<void>.n; }
