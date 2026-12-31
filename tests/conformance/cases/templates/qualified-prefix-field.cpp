/* cf-test
purpose = "Declare a data member of a dependent alias template type."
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
template<class T> struct Box {
  T::template A<int> v;
};
int main() { return Box<X>{}.v.x; }
