/* cf-test
purpose = "Distinct classes in dependent alias declarations have distinct identity"
clauses = ["temp.alias", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace a {struct Row;}
namespace b {struct Row;}
template<class T> using Item = a::Row *;
template<class T> using Item = b::Row *; // cf-fail
