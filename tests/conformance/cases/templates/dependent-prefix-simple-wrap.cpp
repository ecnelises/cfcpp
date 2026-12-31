/* cf-test
purpose = "An explicit typename introduces a nested non-template type in an explicit template argument."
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
template<class U> struct B {
  U v;
};
template<class T> int f() {
  B<typename T::type> b;
  return b.v.x;
}
int main() { return f<X>(); }
