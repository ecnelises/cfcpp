/* cf-test
purpose = "Match fixed and variadic constant parameters against a type in the outer head."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <T> class F> struct Meta {
  static constexpr int value = F<42>::value;
};
template <class T, template <T...> class P> struct More {
  static constexpr int value = P<2, 40>::value;
};
template <int N> struct K {
  static constexpr int value = N;
};
template <int... Ns> struct Sum {
  static constexpr int value = (Ns + ...);
};
static_assert(Meta<int, K>::value == 42 && More<int, Sum>::value == 42);
int main() { return Meta<int, K>::value; }
