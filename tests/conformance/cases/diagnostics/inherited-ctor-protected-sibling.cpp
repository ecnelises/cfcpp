/* cf-test
purpose = "A derived member cannot call a protected constructor through an unrelated sibling"
clauses = ["class.inhctor.init", "class.protected"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
protected:
  Base(int) {}
};
struct Left : Base { using Base::Base; };
struct Right : Base {
  Left make() { return Left(42); } // cf-fail
};
