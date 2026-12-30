/* cf-test
purpose = "Reject an out-of-class defaulted destructor whose member destructor is deleted."
clauses = ["dcl.fct.def.default", "temp.explicit", "class.dtor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct A {
  ~A() = delete;
};
template<class T> struct X {
  T value;
  ~X();
};
template<class T> X<T>::~X() = default; // cf-fail
template struct X<A>;
int main() { return 42; }
