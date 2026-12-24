/* cf-test
purpose = "Require constraints of a type parameter in type requirements."
clauses = ["temp.arg.template", "temp.names"]
mode = "run"
result = 42
years = [20, 23, 26]
*/
template <class T>
concept Wide = sizeof(T) > 1;
template <class> struct X {
  int n = 42;
};
template <class> constexpr int v = 42;
template <template <Wide> class T, class U>
constexpr bool ok = requires { typename T<U>; };
static_assert(ok<X, int> && !ok<X, char>);
int main() { return 42; }
