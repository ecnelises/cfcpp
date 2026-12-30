/* cf-test
purpose = "Form the class specialization of a static member."
clauses = ["class.static.data"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n = sizeof(T) + 38;
};
struct Holder {
  template<class T> static constexpr A<T> x;
};
int main() { return Holder::x<int>.n; }
