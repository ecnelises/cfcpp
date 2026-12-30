/* cf-test
purpose = "Complete the member class after the static initializer that requests a specialization."
clauses = ["temp.point", "class.mem"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
