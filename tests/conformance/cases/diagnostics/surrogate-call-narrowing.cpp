/* cf-test
purpose = "Diagnose narrowing when copy-list-initializing the indirect argument."
clauses = ["over.call.object", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
using Fn = int (*)(int);
struct Task { operator Fn() const; };
int main() {
  return Task{}({40.5}); // cf-fail
}
