/* cf-test
purpose = "Resolve an explicit function pointer target before completing the body."
clauses = ["temp.point", "over.over"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  struct Key;
  inline static int n = static_cast<int (*)()>(&read<Key>)();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
