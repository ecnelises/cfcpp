/* cf-test
purpose = "A right shift inside a nested template-id cannot close its surrounding argument lists"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <int A, int B> struct X {
  static constexpr int value = A + B;
};
template <class T, int N> struct Y {
  static constexpr int value = T::value + N;
};
int main() { return Y<X<(80 >> 1), 1>, 1>::value; }
