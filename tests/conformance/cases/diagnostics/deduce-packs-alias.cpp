/* cf-test
purpose = "An alias template cannot declare a nonfinal parameter pack"
clauses = ["temp.param","temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
*/
template <class... A, class B> using Map = B; // cf-fail
