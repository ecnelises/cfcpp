/* cf-test
purpose = "Displace a previously registered primary initializer."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<class T> int A<T>::n = 1;
template<> int X::n = 42;
int main() { return X::n; }
