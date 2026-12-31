/* cf-test
purpose = "Resolve a detection specialization through a class alias."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
template<class...> using blank = void;
struct Yes {
  using type = int;
};
struct No {};
struct S {
  template<class, class = void> static constexpr bool ok = false;
  template<class T> static constexpr int f() {
    if constexpr (ok<T>) {
      return sizeof(typename T::type) + 38;
    } else
      return 0;
  }
};
using A = S;
template<class T> constexpr bool A::ok<T, blank<typename T::type>> = true;
int main() { return A::f<Yes>() + A::f<No>(); }
