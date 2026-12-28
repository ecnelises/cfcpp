/* cf-test
purpose = "Require braces for a class instantiation within a linkage specification."
clauses = ["dcl.link", "dcl.pre", "temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
export module bad_nested;
extern "C++" {
template<class T> struct Packet {
  T n;
};
}
extern "C++" template struct Packet<int>; // cf-fail
