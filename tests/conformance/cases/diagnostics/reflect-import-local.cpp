/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (using-declaration in the importer)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_local.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_local;
using origin::Item;
constexpr auto r = ^^Item; // cf-fail
