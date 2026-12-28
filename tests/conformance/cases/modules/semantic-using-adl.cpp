/* cf-test
purpose = "Keep candidates from ADL alongside an ordinary using-declaration."
clauses = ["module.reach", "namespace.udecl", "basic.lookup.unqual"]
units = ["units/semantic_using_adl.cppm"]
mode = "run"
result = 42
*/
import semantic_using_adl;
namespace N {
struct X {
  friend int pick(X) { return 42; }
};
} // namespace N
int main() { return API::run(N::X{}); }
