/* cf-test
purpose = "An empty type pack and a singleton type pack give distinct mappings to a pack size query."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_query_bad_empty.cppm"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
import semantic_query_bad_empty;
int main() {
  return choose(0); // cf-fail
}
