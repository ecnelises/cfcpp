/* cf-test
purpose = "Bind a reference in a constant evaluation."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
constexpr int &&f(int &&r) { return r; }
static_assert(f(42) == 42);
int main() { return f(42); }
