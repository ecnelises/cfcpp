/* cf-test
purpose = "Preserve default arguments during namespace-qualified deduction."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
template<class...> using blank = void;
struct Yes {
  using type = int;
};
struct No {};
namespace N {
struct A {
  template<class, class = void> static constexpr bool ok = false;
  template<class T> static constexpr int f() {
    if constexpr (ok<T>) {
      return sizeof(typename T::type) + 38;
    } else
      return 0;
  }
};
} // namespace N
template<class T> constexpr bool N::A::ok<T, blank<typename T::type>> = true;
int main() { return N::A::f<Yes>() + N::A::f<No>(); }
