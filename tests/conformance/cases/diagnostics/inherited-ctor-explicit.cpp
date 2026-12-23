/* cf-test
purpose = "Reject an inherited explicit constructor in copy-list initialization."
clauses = ["class.inhctor.init", "over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Base {
  explicit Base(int) {}
};
struct Derived : Base {
  using Base::Base;
};
int main() {
  Derived d = {1}; // cf-fail
}
