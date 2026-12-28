/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (base method)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_method.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_method;
constexpr auto r = ^^B::fn; // cf-fail
