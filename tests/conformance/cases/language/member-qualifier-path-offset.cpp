/* cf-test
purpose = "Include the offset of an intermediate qualifier when looking up an indirect data member."
clauses = ["expr.ref", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Padding {
  long long bytes[3];
};
struct Root {
  int x;
};
struct Middle : Root {};
struct D : Padding, Middle {};
int main() {
  D d{};
  d.Middle::x = 42;
  return d.bytes[0] == 0 ? d.x : 1;
}
