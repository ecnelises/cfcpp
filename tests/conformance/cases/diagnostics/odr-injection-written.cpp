/* cf-test
purpose = "An injected definition and a written definition of the same class conflict even when the layout agrees."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate"]
years = [26]
units = ["units/odr-injection-written.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
struct Packet { int value; }; // cf-fail
