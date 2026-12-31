/* cf-test
purpose = "Declare a local alias for a member type of a dependent member template specialization."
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
  using V = T::template R<int>::type;
  return V{}.x;
}
int main() { return f<X>(); }
