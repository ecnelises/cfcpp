/* cf-test
purpose = "Each element of an alignment pack has to be valid even if a later element is stricter."
clauses = ["dcl.align", "temp.variadic"]
mode = "diagnose"
code = "E.sema"
*/
template<int... N> struct S {
    alignas(N...) char c; // cf-fail
};
S<3, 8> data;
