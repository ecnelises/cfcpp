/* cf-test
purpose = "Reject an explicit instantiation directly prefixed with export."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
export module bad_direct;
export template<class T> T twice(T x) { return x + x; }
export template int twice<int>(int); // cf-fail
