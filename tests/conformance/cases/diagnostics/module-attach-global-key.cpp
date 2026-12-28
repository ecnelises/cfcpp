/* cf-test
purpose = "Preserve the class key of a global union template declared in a linkage specification."
clauses = ["module.unit", "basic.link", "temp.inst"]
units = ["units/attach_global_key.cppm"]
mode = "diagnose"
code = "E.template.redecl"
*/
import attach_global_key;
template<class U> struct Y { // cf-fail
  U x;
};
