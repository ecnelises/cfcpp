/* cf-test
purpose = "Accept a deduced return type in a complete-class context."
clauses = ["temp.inst", "dcl.spec.auto"]
mode = "run"
result = 42
*/
template<class T> auto read() { return T::value; }
struct Container {
  struct Key;
  static int run() { return read<Key>(); }
  static inline int n = run();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
