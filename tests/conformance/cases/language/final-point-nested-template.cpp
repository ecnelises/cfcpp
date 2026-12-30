/* cf-test
purpose = "A member template of a fully known specialization can depend on another unfinished class."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class U> struct Holder {
  template<class T> int read() { return T::value; }
};
struct Container {
  struct Key;
  inline static int n = Holder<int>{}.read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
