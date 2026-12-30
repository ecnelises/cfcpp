/* cf-test
purpose = "Finish a class template static member after completing the nested argument."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct Holder {
  static int read() { return T::value; }
};
struct Container {
  struct Key;
  inline static int n = Holder<Key>::read();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
