/* cf-test
purpose = "Take the address of a runtime specialization during initialization."
clauses = ["temp.point", "over.over"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  struct Key;
  inline static int n = (&read<Key>)();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
