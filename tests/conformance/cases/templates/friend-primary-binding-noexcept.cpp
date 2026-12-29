/* cf-test
purpose = "Form a member exception condition using another specialization."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class U> friend struct F;
};
template<class T> struct F {
  using P = T;
  int f() noexcept(sizeof(typename F<int>::P) == 4) { return A::ok; }
};
int main() { return noexcept(F<char>{}.f()) ? 42 : 1; }
