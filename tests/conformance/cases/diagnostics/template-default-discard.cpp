/* cf-test
purpose = "Check the head of a default template even if the nested alias discards its parameter."
clauses = ["temp.arg.template", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.template"
*/
template<int> struct Table {};
template<class T, template<class> class Make = Table> using Discard = T;
template<class T> using Nested = Discard<T>; // cf-fail
Nested<int> invalid;
