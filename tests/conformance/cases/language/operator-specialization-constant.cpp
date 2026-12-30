/* cf-test
purpose = "Evaluate a specialized operator while retaining the primary for other arguments."
clauses = ["temp.expl.spec", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct A {
  constexpr T operator*() const { return 1; }
};
template<> constexpr int A<int>::operator*() const { return 42; }
static_assert(*A<int>{} == 42 && *A<long>{} == 1);
int main() { return *A<int>{}; }
