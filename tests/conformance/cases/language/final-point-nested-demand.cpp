/* cf-test
purpose = "A dependent function called by a specialization may need the completed class as well."
clauses = ["temp.point", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int raw() { return T::value; }
template<class T> int read() { return raw<T>(); }
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
