/* cf-test
purpose = "An ordinary class may use a member template with a later-completed argument."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
struct Holder {
  template<class T> int read() { return T::value; }
};
struct Container {
  struct Key;
  inline static int n = Holder{}.read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
