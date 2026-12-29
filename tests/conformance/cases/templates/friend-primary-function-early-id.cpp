/* cf-test
purpose = "Preserve a specialization called before a namespace definition with an explicit template-id."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> friend int f(X, U);
};
int prior() { return f(X<int>{}, 1); }
template<class V> int f(X<int>, V) { return 21; }
int main() { return prior() + f(X<int>{}, 1); }
