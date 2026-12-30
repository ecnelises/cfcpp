/* cf-test
purpose = "Retain the specialization when its primary definition appears later."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n = 42;
template<class T> int A<T>::n = 1;
int main() { return X::n; }
