/* cf-test
purpose = "Parentheses around the function name suppress argument-dependent lookup while retaining ordinary candidates."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { struct N {}; int read(N) { return 0; } }
template<class T> int read(T) { return 42; }
int main() { return (read)(data::N{}); }
