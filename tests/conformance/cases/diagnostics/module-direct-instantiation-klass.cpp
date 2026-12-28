/* cf-test
purpose = "Reject a class instantiation directly prefixed with export."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
mode = "diagnose"
code = "E.template.instantiation"
*/
export module bad_class;
export template<class T> struct Packet {
  T n;
};
export template struct Packet<int>; // cf-fail
