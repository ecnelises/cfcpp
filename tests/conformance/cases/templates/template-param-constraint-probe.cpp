/* cf-test
purpose = "Treat unsatisfied parameter constraints as substitution failure."
clauses = ["temp.arg.template", "temp.names"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept Wide = sizeof(T) > 1;
template <class> struct X {
  int n = 42;
};
template <class> constexpr int v = 42;
template <template <Wide> auto V, class U>
constexpr bool ok = requires { V<U>; };
static_assert(ok<v, int> && !ok<v, char>);
int main() { return 42; }
