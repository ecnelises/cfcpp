/* cf-test
purpose = "Both calls use a single function specialization for an incomplete member class."
clauses = ["temp.point", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  struct Key;
  inline static int n = read<Key>() + read<Key>() - 42;
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
