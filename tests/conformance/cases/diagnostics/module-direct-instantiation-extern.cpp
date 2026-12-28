/* cf-test
purpose = "Reject an explicit instantiation declaration directly prefixed with export."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
export module bad_extern;
export template<class T> T twice(T x) { return x + x; }
export extern template int twice<int>(int); // cf-fail
