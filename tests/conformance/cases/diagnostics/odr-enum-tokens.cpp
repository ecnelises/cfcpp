/* cf-test
purpose = "A named enumeration definition must use identical enumerator tokens."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-enum-tokens.cc"]
*/
enum class Color { red, blue }; // cf-fail
