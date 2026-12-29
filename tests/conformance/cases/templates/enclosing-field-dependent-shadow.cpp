/* cf-test
purpose = "The substituted field still hides a namespace variable."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
double n;
template<class T> struct A {
  T n;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A<int>::B;
  return sizeof(X) + 38;
}
