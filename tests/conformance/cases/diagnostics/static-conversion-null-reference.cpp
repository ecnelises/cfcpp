/* cf-test
purpose = "The special bool initialization rule does not create a reference conversion."
clauses = ["expr.static.cast", "dcl.init.ref"]
mode = "diagnose"
code = "E.cast.static"
*/
void consume(const bool &);
void f(decltype(nullptr) n) {
  consume(static_cast<const bool &>(n)); // cf-fail
}
