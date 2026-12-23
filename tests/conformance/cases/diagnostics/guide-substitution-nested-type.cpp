/* cf-test
purpose = "Preserve errors in class definitions instantiated from a guide return type."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.lookup.type"
*/
template <class T> struct Info {
  using type = typename T::type; // cf-fail
};
template <class T> struct X {
  X(T) {}
};
template <class I> X(I) -> X<typename Info<I>::type>;
int main() { X x(42); }
