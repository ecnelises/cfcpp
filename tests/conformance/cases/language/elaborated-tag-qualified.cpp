/* cf-test
purpose = "Find the incomplete tag with namespace qualification."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  struct S *p;
};
} // namespace N
N::S *p;
int main() { return p == nullptr ? 42 : 1; }
