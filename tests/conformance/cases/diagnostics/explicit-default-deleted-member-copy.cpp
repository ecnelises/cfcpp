/* cf-test
purpose = "A deleted member copy prevents the out-of-class defaulted copy definition."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.copy.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct A {
  A(const A &) = delete;
};
template<class T> struct X {
  T value;
  X(const X &);
};
template<class T> X<T>::X(const X &) = default; // cf-fail
template struct X<A>;
int main() { return 42; }
