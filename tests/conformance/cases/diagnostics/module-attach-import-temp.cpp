/* cf-test
purpose = "Check the attachment of an imported class template before completing it."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_temp.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_temp;
template<class T> struct A { // cf-fail
  T v;
};
