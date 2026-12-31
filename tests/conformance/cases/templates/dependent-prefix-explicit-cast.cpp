/* cf-test
purpose = "The template prefix introduces a dependent template-id in a static_cast target."
clauses = ["temp.names", "temp.res"]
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
template<class T> int f() { return static_cast<T::template A<int>>(Val{}).x; }
int main() { return f<X>(); }
