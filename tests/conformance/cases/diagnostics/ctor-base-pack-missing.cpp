/* cf-test
purpose = "Check overload resolution independently for each expanded base."
clauses = ["temp.variadic", "class.base.init", "over.match.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  A(int) {}
};
struct B {
  B(int, int) {}
};
template <class... Bases> struct Derived : Bases... {
  template <class... T> Derived(T... args) : Bases(args)... {} // cf-fail
};
int main() {
  Derived<A, B> obj(20, 22);
  return 42;
}
