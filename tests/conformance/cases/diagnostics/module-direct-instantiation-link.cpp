/* cf-test
purpose = "Require braces for an explicit instantiation within a linkage specification."
clauses = ["dcl.link", "dcl.pre", "temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
export module bad_link;
extern "C++" {
template<class T> T twice(T x) { return x + x; }
}
extern "C++" template int twice<int>(int); // cf-fail
