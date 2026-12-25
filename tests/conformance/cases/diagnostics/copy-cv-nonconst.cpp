/* cf-test
purpose = "A mutable field with only a non-const copy still prevents a const copy parameter."
clauses = ["class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Member { Member() = default; Member(Member&) {} };
struct Row { mutable Member m; };
int main() {
  const Row a{};
  Row b = a; // cf-fail
}
