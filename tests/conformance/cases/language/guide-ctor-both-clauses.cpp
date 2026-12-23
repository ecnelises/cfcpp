/* cf-test
purpose = "Check a constructor template head before its trailing clause."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct Width {
  static constexpr int n = T::width;
  template <class U>
    requires(sizeof(U) == n)
  constexpr Width(T, U u) noexcept
    requires(sizeof(u) > 1)
  {}
};
struct X {
  static constexpr int width = 4;
};
int main() {
  Width w(X{}, 1);
  return 42;
}
