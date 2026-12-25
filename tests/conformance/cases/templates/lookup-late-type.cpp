/* cf-test
purpose = "A later type alias in a nested namespace cannot replace a type from the definition context"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
using Number = int;
namespace N {
template<class> int size() { return sizeof(Number) == sizeof(int) ? 42 : 0; }
using Number = char;
}
int main() { return N::size<void>(); }
