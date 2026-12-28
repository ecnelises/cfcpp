/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (class-scope using enum declaration)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_classenum.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_classenum;
constexpr auto r = ^^B::Item; // cf-fail
