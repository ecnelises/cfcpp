/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (base field)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_field.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_field;
constexpr auto r = ^^B::x; // cf-fail
