/* cf-test
purpose = "An explicit class instantiation requires a definition"
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> class Box;
extern template class Box<int>; // cf-fail
