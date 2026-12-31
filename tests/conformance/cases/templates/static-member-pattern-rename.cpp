/* cf-test
purpose = "Retain independent renamed parameters in outer and inner heads."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> static constexpr int n = 0;
};
template<class X>
template<class V>
constexpr int A<X>::n<V *> = sizeof(X) + sizeof(V) + 37;
int main() { return A<char>::n<int *>; }
