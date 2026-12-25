/* cf-test
purpose = "A new alias declaration must preserve the number of template parameters"
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class> using Alias = int;
template<class, class> using Alias = int; // cf-fail
