/* cf-test
purpose = "Reject direct reflection through a using-declaration after import (chain of using-declarations)."
clauses = ["expr.reflect", "module.reach", "namespace.udecl"]
years = [26]
units = ["units/reflect_import_chain.cppm"]
mode = "diagnose"
code = "E.reflect.using"
*/
import reflect_import_chain;
constexpr auto r = ^^api::item; // cf-fail
