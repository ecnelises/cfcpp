/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (globally attached class)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_ctype.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_ctype;
constexpr auto r = ^^api::Item; // cf-fail
