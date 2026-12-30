/* cf-test
purpose = "Require an available constexpr body for a potentially constant initializer."
clauses = ["temp.inst", "dcl.constexpr"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> constexpr int read() { return T::value; } // cf-fail
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
