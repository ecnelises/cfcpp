/* cf-test
purpose = "The template prefix introduces a dependent template-id in a default type template argument."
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
template<class T, class P = T::template A<int>> struct B {
  P v;
};
int main() { return B<X>{}.v.x; }
