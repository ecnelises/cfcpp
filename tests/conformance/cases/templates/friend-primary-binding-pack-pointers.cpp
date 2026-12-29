/* cf-test
purpose = "Expand each class argument into a distinct pointer."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
class A {
  static constexpr int ok = 42;
  template<class... U> friend struct F;
};
template<class... Ts> struct F {
  F<Ts *...> *f(F<Ts *...> *p) { return p; }
};
int main() {
  F<int *, char *> a{};
  return F<int, char>{}.f(&a) == &a ? 42 : 1;
}
