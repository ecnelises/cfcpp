/* cf-test
purpose = "Reject use of a private member alias outside its scope."
clauses = ["dcl.typedef", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class C {
  using A = struct {
    int x;
  };
};
int main() {
  C::A a{42}; // cf-fail
  return a.x;
}
