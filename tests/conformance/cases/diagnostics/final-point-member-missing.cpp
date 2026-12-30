/* cf-test
purpose = "Diagnose a member template body whose argument never becomes complete."
clauses = ["temp.inst", "temp.point"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Holder {
  template<class T> int read() { return T::value; } // cf-fail
};
struct Container {
  struct Key;
  inline static int n = Holder{}.read<Key>();
};
int main() { return Container::n; }
