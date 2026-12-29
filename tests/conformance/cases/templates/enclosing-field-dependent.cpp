/* cf-test
purpose = "Use the instantiated type of an enclosing field."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T n;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A<int>::B;
  return X{42}.x;
}
