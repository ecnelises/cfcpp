/* cf-test
purpose = "A named enumeration may not use different underlying types through the same alias."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "diagnose"
code = "E.odr.ifndr.type"
units = ["units/odr-enum-type.cc"]
*/
using Base = long;
enum Kind : Base { k }; // cf-fail
