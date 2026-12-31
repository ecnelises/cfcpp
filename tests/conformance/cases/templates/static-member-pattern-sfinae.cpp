/* cf-test
purpose = "Discard the member partial when substitution of the nested type fails."
clauses = ["temp.spec", "temp.deduct"]
mode = "run"
result = 42
*/
template<class...> using blank = void;
struct Yes {
  using type = int;
};
struct No {};
struct A {
  template<class, class = void> static constexpr bool ok = false;
  template<class T> static constexpr int f() {
    if constexpr (ok<T>) {
      return sizeof(typename T::type) + 38;
    } else
      return 0;
  }
};
template<class T> constexpr bool A::ok<T, blank<typename T::type>> = true;
int main() { return A::f<Yes>() + A::f<No>(); }
