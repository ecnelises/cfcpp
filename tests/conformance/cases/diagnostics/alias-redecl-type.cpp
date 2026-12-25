/* cf-test
purpose = "Two alias templates in one scope cannot change an unqualified fundamental type"
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> using Value = int;
template<class T> using Value = char; // cf-fail
