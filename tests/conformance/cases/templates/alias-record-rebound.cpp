/* cf-test
purpose = "A forward primary retains its identity and parameter bindings after its definition renames a parameter."
clauses = ["temp.alias", "temp.inst"]
mode = "run"
result = 42
*/
template<class U> struct Cell;
template<class T> using Value = Cell<const T>;
using Stored = Value<int>;
template<class V> struct Cell { V value; };
int main() { return Stored{42}.value; }
