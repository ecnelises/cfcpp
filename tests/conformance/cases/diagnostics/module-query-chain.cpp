/* cf-test
purpose = "Retain the size computed from a preceding default in the imported mapping."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_chain.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_chain;
int main() {
  return choose(0); // cf-fail
}
