/* cf-test
purpose = "A call in a member definition can use the completed nested class."
clauses = ["temp.point", "class.mem"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  struct Key;
  static int run() { return read<Key>(); }
  static inline int n = run();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
