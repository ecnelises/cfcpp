/* cf-test
purpose = "An explicit static cast cannot introduce a nonthrowing function type."
clauses = ["expr.static.cast", "conv.fctptr"]
mode = "diagnose"
code = "E.cast.static"
*/
void f();
void (*a)() noexcept = static_cast<void (*)() noexcept>(&f); // cf-fail
