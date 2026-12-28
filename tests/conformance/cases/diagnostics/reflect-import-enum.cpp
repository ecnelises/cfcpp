/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (enumeration)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_enum.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_enum;
constexpr auto r = ^^api::Item; // cf-fail
