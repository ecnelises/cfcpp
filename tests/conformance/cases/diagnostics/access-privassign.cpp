/* cf-test
purpose = "A defaulted private assignment operator must remain inaccessible."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  X &operator=(const X &) = default;
};
int main() {
  X a;
  X b;
  a = b; // cf-fail
}
