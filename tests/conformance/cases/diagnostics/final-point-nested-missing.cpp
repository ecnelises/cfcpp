/* cf-test
purpose = "A member template with a complete owner can still require an incomplete argument."
clauses = ["temp.inst", "temp.point"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class U> struct Holder {
  template<class T> int read() { return T::value; } // cf-fail
};
struct Container {
  struct Key;
  inline static int n = Holder<int>{}.read<Key>();
};
int main() { return Container::n; }
