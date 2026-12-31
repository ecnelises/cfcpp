/* cf-test
purpose = "An explicit typename introduces a nested non-template type in a sizeof operand."
clauses = ["temp.res"]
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
  return sizeof(typename T::type) == sizeof(int) ? 42 : 1;
}
int main() { return f<X>(); }
