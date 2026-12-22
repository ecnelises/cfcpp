/* cf-test
purpose = "An export declaration cannot directly declare a partial specialization"
clauses = ["module.interface","temp.decls"]
mode = "diagnose"
code = "E.module.export"
*/
export module spec;
export template<class T> struct Box {};
export template<class T> struct Box<T*> {}; // cf-fail
