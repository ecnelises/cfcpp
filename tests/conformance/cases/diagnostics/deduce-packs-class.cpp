/* cf-test
purpose = "A primary class template must place its parameter pack last"
clauses = ["temp.param","temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
*/
template <class... A, class B> struct L {}; // cf-fail
