/* cf-test
purpose = "Match the specialization when the enum follows the partial declaration."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
template<class...> using void_t = void;
template<class T, class U = void> struct C {
  static constexpr int v = 0;
};
template<class T> struct C<T, void_t<decltype(T::mark)>> {
  static constexpr int v = 42;
};
enum class F { mark = 42 };
int main() { return C<F>::v; }
