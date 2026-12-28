/* cf-test
purpose = "Use the deduced function pointer type when invoking a constant template argument."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto> struct X {};
template<class> struct Select {};
template<class T, T P> struct Select<X<P>> {
  static int call() { return P(); }
};
int f() { return 42; }
int main() { return Select<X<&f>>::call(); }
