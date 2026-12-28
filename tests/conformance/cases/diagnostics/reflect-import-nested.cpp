/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (base type)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_nested.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_nested;
constexpr auto r = ^^B::Item; // cf-fail
