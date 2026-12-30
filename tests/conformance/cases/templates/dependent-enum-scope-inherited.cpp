/* cf-test
purpose = "Select the specialization for an inherited class enumerator."
clauses = ["temp.deduct"]
mode = "run"
result = 42
*/
struct B {
  enum { mark = 42 };
};
struct F : B {};
template<class...> using void_t = void;
template<class T, class U = void> struct C {
  static constexpr int v = 0;
};
template<class T> struct C<T, void_t<decltype(T::mark)>> {
  static constexpr int v = 42;
};
int main() { return C<F>::v; }
