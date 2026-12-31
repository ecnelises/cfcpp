/* cf-test
purpose = "Select a well-formed dependent branch with an alias template that detects a nested type."
clauses = ["temp.spec", "temp.deduct"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  template<typename, typename = void> static constexpr bool ok = false;
  template<class T> static int f() {
    if constexpr (ok<T>) {
      return T::value;
    }
    return 0;
  }
};
template<class...> using Void = void;
template<class T> constexpr bool A::ok<T, Void<typename T::type>> = true;
} // namespace N
struct Yes {
  using type = int;
  static constexpr int value = 42;
};
struct No {};
int main() { return N::A::f<Yes>() + N::A::f<No>(); }
