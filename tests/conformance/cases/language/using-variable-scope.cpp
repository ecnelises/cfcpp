/* cf-test
purpose = "A using-declaration binds the original object only inside its namespace."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
int n = 10;
}
namespace b {
using a::n;
} // namespace b
int n = 32;
int main() {
  b::n += 1;
  return &a::n == &b::n && a::n == 11 ? n + b::n - 1 : 0;
}
