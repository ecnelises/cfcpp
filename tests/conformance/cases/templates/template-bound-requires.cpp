/* cf-test
purpose = "Observe invalid and incompatible nested heads as unsatisfied type requirements."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <T> class F> struct A {
  static constexpr int value = F<42>::value;
};
template <int N> struct Box {
  static constexpr int value = N;
};
template <class T>
concept CanUse = requires { typename A<T, Box>; };
static_assert(CanUse<int> && !CanUse<void> && !CanUse<int *>);
int main() { return A<int, Box>::value; }
