/* cf-test
purpose = "Reject an explicit constructor in copy-list-initialization of an indirect call parameter."
clauses = ["expr.call", "dcl.init.list", "over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Number { explicit Number(int); };
int take(Number);
int main() {
  int (*p)(Number) = take;
  return p({40}); // cf-fail
}
