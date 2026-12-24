/* cf-test
purpose = "Decompose a parameter without requiring its values for type queries"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int i;
  short j;
};
consteval long f(S s) {
  long r = 0;
  template for (auto x : s) { r += sizeof(x); }
  return r;
}
static_assert(f(S{}) == sizeof(int) + sizeof(short));
int main() { return 7 * f(S{}); }
