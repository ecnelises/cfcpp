/* cf-test
purpose = "Match a dependent constant type two template parameter lists deep."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <template <T> class> class Adapter> struct Map {
  template <T N> struct Value {
    static constexpr T value = N;
  };
  int run() { return Adapter<Value>::run(); }
};
template <template <int> class C> struct Apply {
  static int run() { return C<42>::value; }
};
int main() { return Map<int, Apply>{}.run(); }
