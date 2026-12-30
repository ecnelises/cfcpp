/* cf-test
purpose = "Taking a specialization address still requires a valid definition."
clauses = ["temp.point", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int read() { return T::value; } // cf-fail
struct Container {
  struct Key;
  inline static int n = (&read<Key>)();
};
int main() { return Container::n; }
