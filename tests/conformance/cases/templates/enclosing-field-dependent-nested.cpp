/* cf-test
purpose = "Retain enclosing bindings across an additional member template."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T n;
  struct B {
    template<class U> struct C {
      decltype(n) x;
      U y;
    };
  };
};
int main() {
  using X = A<int>::B;
  return X::C<int>{40, 2}.x + 2;
}
