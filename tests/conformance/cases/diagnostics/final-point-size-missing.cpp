/* cf-test
purpose = "Diagnose applying sizeof to a type that remains incomplete."
clauses = ["temp.point", "expr.sizeof"]
mode = "diagnose"
code = "E.template"
*/
template<class T> int read() { return sizeof(T) + 41; } // cf-fail
struct Container {
  struct Key;
  inline static int n = read<Key>();
};
int main() { return Container::n; }
