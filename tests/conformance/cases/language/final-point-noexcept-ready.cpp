/* cf-test
purpose = "Determine an exception specification in a complete-class context."
clauses = ["temp.inst", "except.spec"]
mode = "run"
result = 42
*/
template<class T> int read() noexcept(T::value > 0) { return 42; }
struct Container {
  struct Key;
  static int run() { return read<Key>(); }
  static inline int n = run();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
