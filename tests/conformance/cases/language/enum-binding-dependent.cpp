/* cf-test
purpose = "Refer to an enum in a dependent type at instantiation."
clauses = ["dcl.type.elab", "temp.dep"]
mode = "run"
result = 42
*/
template<class T> int f() {
  enum T::E e = T::v;
  return e;
}
struct A {
  enum E { v = 42 };
};
int main() { return f<A>(); }
