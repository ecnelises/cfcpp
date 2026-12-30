/* cf-test
purpose = "Evaluate the required exception specification at the use."
clauses = ["temp.inst", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int read() noexcept(T::value > 0) { return 42; } // cf-fail
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    static constexpr int value = 42;
  };
};
int main() { return Container::n; }
