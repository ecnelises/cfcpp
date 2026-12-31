/* cf-test
purpose = "An unmarked dependent qualified name cannot serve as a type in a sizeof operand."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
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
template<class T> int f() { return sizeof(T::type) == sizeof(int) ? 42 : 1; } // cf-fail
int main() { return f<X>(); }
