/* cf-test
purpose = "Satisfy a prior use when the static member definition becomes reachable."
clauses = ["temp.inst","temp.static"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static int n;
};
int value() { return X<int>::n; }
template <class U> int X<U>::n = 42;
int main() { return value(); }
