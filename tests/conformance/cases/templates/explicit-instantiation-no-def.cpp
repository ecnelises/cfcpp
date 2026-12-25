/* cf-test
purpose = "A function instantiation definition without a template body is diagnosed"
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> int get(T);
template int get(int); // cf-fail
