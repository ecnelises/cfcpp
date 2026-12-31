/* cf-test
purpose = "Disambiguate both the qualifier and its member type in a sizeof operand."
clauses = ["temp.res", "temp.names"]
mode = "run"
result = 42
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
  return sizeof(typename T::template R<int>::type) == sizeof(int) ? 42 : 1;
}
int main() { return f<X>(); }
