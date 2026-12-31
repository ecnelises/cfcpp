/* cf-test
purpose = "A template keyword on the qualifier does not introduce its member as a type in a sizeof operand."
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
  return sizeof(T::template R<int>::type) == sizeof(int) ? 42 : 1; // cf-fail
}
int main() { return f<X>(); }
