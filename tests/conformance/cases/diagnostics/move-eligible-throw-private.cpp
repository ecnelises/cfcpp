/* cf-test
purpose = "Check copy accessibility in a context unrelated to the exception type."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
struct X {
  X() {}
  static void fail() { throw X{}; } // cf-fail

private:
  X(const X &) {}
};
