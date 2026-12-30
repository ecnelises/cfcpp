/* cf-test
purpose = "A placeholder return type must be known when used in an inline static initializer."
clauses = ["temp.inst", "dcl.spec.auto"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> auto read() { return T::value; } // cf-fail
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
