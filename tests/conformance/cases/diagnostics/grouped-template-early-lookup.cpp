/* cf-test
purpose = "A non-dependent call cannot use a function declared later."
clauses = ["dcl.meaning", "temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int(f)(T x) { return missing(1); } // cf-fail
int missing(int);
int main() { return f(42); }
