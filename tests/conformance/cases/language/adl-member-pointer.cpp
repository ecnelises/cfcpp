/* cf-test
purpose = "A pointer to data member associates the class declaring the member."
clauses = ["basic.lookup.argdep","dcl.mptr"]
mode = "run"
result = 42
*/
namespace data {
struct N { int n; };
int read(int N::*p) { return N{42}.*p; }
}
int main() { return read(&data::N::n); }
