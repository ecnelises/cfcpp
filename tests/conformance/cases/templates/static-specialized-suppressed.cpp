/* cf-test
purpose = "Avoid instantiating an invalid dependent primary initializer after specialization."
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
template<class T> int A<T>::n = T::missing;
int main() { return X::n; }
