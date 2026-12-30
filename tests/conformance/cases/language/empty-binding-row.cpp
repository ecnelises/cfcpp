/* cf-test
purpose = "Bind an inner array to a parameter with a deduced extent."
clauses = ["expr.const", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T, int N> constexpr int index(T (&values)[N]) {
  return values[N - 1];
}
constexpr int a[2][2]{{1, 2}, {3, 42}};
static_assert(index(a[1]) == 42);
int main() { return index(a[1]); }
