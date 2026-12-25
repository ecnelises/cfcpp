/* cf-test
purpose = "A positional parameter cannot replace a fixed class in an alias redeclaration"
clauses = ["temp.alias", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {};
template<class T> using Item = const X &;
template<class X> using Item = const X &; // cf-fail
