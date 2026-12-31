/* cf-test
purpose = "A mixed overload set cannot expose a newly attached function with module linkage."
clauses = ["module.unit", "module.import", "namespace.udecl", "module.interface"]
mode = "diagnose"
units = ["units/semantic_part_using_after_0.cppm"]
code = "E.module.linkage"
*/
export module semantic_part_using_after;
export import :core;

namespace N {
int f(double) { return 42; }
}                  // namespace N
export using N::f; // cf-fail
