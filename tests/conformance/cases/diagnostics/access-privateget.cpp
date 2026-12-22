/* cf-test
purpose = "A member using-declaration cannot introduce an inaccessible name."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
private:
  int get() { return 42; }
};
struct D : B {
public:
  using B::get; // cf-fail
};
int main() {
  D d;
  return d.get();
}
