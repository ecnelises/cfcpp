/* cf-test
purpose = "An implementation partition cannot be re-exported from the primary interface"
clauses = ["module.import"]
mode = "diagnose"
units = ["units/internal.cppm"]
code = "E.module.export"
*/
export module detail;
export import :helper; // cf-fail
