/* cf-test
purpose = "The most-derived default constructor cannot omit an uninitializable virtual base."
clauses = ["class.default.ctor","class.base.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct V {
  V(int) {}
};
struct X : virtual V {
  X() : V(1) {}
};
struct D : X {};
int main() { D d; } // cf-fail
