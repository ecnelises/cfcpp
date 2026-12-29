/* cf-test
purpose = "Inspect a dependent field from a deferred method."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T n;
  struct B {
    int f() { return sizeof(n) + 38; }
  };
};
int main() {
  using X = A<int>::B;
  return X{}.f();
}
