/* cf-test
purpose = "Invoke the address of an explicitly selected specialization"
clauses = ["dcl.fct","func.invoke","over.over"]
mode = "run"
result = 42
years = [23,26]
hosted = true
*/
#include <functional>
struct S {
  int x;
  constexpr int get(this const auto &self) { return self.x; }
};
int main() {
  const S s{42};
  auto p = &S::get<S>;
  return std::invoke(p, s);
}
