/* cf-test
purpose = "Static conversion to void pointer excludes function pointers."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.static"
*/
void f();
void *a = static_cast<void *>(&f); // cf-fail
