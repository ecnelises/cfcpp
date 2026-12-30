/* cf-test
purpose = "Expand two arguments naming the same incomplete member class."
clauses = ["temp.point", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> int read() { return (T::value + ...); }
struct Container {
  struct Key;
  inline static int n = read<Key, Key>() / 2;
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
