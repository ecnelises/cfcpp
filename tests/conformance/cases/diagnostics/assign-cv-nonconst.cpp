/* cf-test
purpose = "A member's non-const assignment prevents binding the outer source as const."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.assign.deleted"
*/
struct Member { Member& operator=(Member&) { return *this; } };
struct Row { mutable Member m; };
int main() {
  const Row a{};
  Row b;
  b = a; // cf-fail
}
