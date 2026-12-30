/* cf-test
purpose = "Check a constexpr definition in a complete-class context."
clauses = ["temp.inst", "dcl.constexpr"]
mode = "run"
result = 42
*/
template<class T> constexpr int read() { return T::value; }
struct Container {
  struct Key;
  static int run() { return read<Key>(); }
  static inline int n = run();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
