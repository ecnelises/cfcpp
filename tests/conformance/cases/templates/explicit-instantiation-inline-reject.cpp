/* cf-test
purpose = "The keyword inline may not be repeated on the declaration of an instantiation"
clauses = ["temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
template<class T> inline int dummy(T) {return 1;}
extern template inline int dummy(int); // cf-fail
