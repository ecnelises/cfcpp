/* cf-test
purpose = "Match a size query on a class alias with a query contributed by a named concept."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_member_map_alias_query.cppm"]
mode = "run"
result = 42
*/
import semantic_member_map_alias_query;
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
