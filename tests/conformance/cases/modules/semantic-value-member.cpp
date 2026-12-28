/* cf-test
purpose = "Look up a member type supplied by the consumer when binding an imported constant."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_member.cppm"]
mode = "run"
result = 42
*/
import semantic_value_member;
struct Kind {
  using type = int;
};
static_assert(key<Kind, 42> == 42);
int main() { return key<Kind, 42>; }
