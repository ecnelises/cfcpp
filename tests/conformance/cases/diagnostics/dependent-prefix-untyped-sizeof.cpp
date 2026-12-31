/* cf-test
purpose = "Marking a dependent template leaves the typename requirement in a sizeof operand."
clauses = ["temp.res", "temp.names"]
mode = "diagnose"
code = "E.template.typename"
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T> int f() {
  return sizeof(T::template A<int>) == sizeof(int) ? 42 : 1; // cf-fail
}
int main() { return f<X>(); }
