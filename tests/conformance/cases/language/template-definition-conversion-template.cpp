/* cf-test
purpose = "Match a renamed conversion function template outside an ordinary class."
clauses = ["temp.mem","class.conv.fct"]
mode = "run"
result = 42
*/
struct S {
  int n;
  template <class T> operator T() const;
};
template <class U> S::operator U() const { return U(n); }
int main() { return int(S{42}); }
