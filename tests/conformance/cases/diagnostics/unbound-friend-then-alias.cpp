/* cf-test
purpose = "A type alias conflicts with a hidden primary in its namespace."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
using F = int; // cf-fail
int main() { return 42; }
