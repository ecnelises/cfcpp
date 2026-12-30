/* cf-test
purpose = "Inspect a member of an extern instantiated constexpr object."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct S {
  int n;
  constexpr S() : n(42) {}
};
template<class T> constexpr T v{};
extern template const S v<S>;
static_assert(v<S>.n == 42);
int main() { return 42; }
