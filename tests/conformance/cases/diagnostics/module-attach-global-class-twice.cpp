/* cf-test
purpose = "Reject redefinition of an imported global class template."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_class_twice.cppm"]
mode = "diagnose"
code = "E.template.redecl"
*/
import attach_global_class_twice;
template<class U> struct A { // cf-fail
  U x;
};
