/* cf-test
purpose = "Resolve a nested class's detection specialization."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
template<class...> using blank = void;
struct Yes {
  using type = int;
};
struct No {};
struct O {
  struct A {
    template<class, class = void> static constexpr bool ok = false;
    template<class T> static constexpr int f() {
      if constexpr (ok<T>) {
        return sizeof(typename T::type) + 38;
      } else
        return 0;
    }
  };
};
template<class T> constexpr bool O::A::ok<T, blank<typename T::type>> = true;
int main() { return O::A::f<Yes>() + O::A::f<No>(); }
