/* cf-test
purpose = "A defaulted private copy constructor is inaccessible to unrelated callers."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  X(const X &) = default;

public:
  X() = default;
};
int main() {
  X x;
  X y = x; // cf-fail
}
