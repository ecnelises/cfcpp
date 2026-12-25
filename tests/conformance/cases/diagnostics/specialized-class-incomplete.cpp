/* cf-test
purpose = "A forward specialization suppresses implicit instantiation of a complete primary."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct Box { T n; };
template<> struct Box<int>;
Box<int> item; // cf-fail
