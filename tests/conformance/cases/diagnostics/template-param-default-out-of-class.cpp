/* cf-test
purpose = "Do not inherit the class scope default in an out-of-class definition."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class T> struct Box {
  T value;
};
template <template <class = float> class TT> struct A {
  int f();
  int g() { return sizeof(TT<>); }
};
template <template <class> class T> int A<T>::f() { return sizeof(T<>); } // cf-fail
int main() { return A<Box>{}.f(); }
