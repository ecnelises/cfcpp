/* cf-test
purpose = "A void pointer cannot supply an object or function for indirection."
clauses = ["over.built", "expr.unary.op"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  operator void *() const { return nullptr; }
};
int main() {
  *C{}; // cf-fail
  return 42;
}
