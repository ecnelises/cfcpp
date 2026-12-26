/* cf-test
purpose = "An explicit specialization cannot have C language linkage."
clauses = ["dcl.link", "temp.pre"]
mode = "diagnose"
code = "E.linkage.template"
*/
template<class T> int twice(T);
extern "C" {
template<> int twice(int); // cf-fail
}
