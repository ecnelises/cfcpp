/* cf-test
purpose = "Apply the inner default in the member definition only in its own scope."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T> struct Box {
  T value;
};
template <template <class = float> class TT> struct A {
  int f();
  int g() { return sizeof(TT<>); }
};
template <template <class = char> class T> int A<T>::f() { return sizeof(T<>); }
int main() {
  A<Box> a;
  return a.f() * 38 + a.g();
}
