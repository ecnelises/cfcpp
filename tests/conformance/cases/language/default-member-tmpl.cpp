/* cf-test
purpose = "Evaluate a dependent member initializer only in the selected specialization"
clauses = ["temp.inst","class.base.init"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct X {
  int x = T::answer;
};
struct A {
  static constexpr int answer = 42;
};
int main() {
  X<A> x{};
  return x.x;
}
