/* cf-test
purpose = "Permit an anonymous union in a namespace with internal linkage."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
namespace {
union {
  int i;
  char c;
};
} // namespace
int main() {
  i = 42;
  return i;
}
