/* cf-test
purpose = "Bind the correct enclosing value when both imported packs hold constants."
clauses = ["module.import", "temp.mem", "temp.variadic", "temp.deduct.call"]
units = ["units/semantic_member_pair_constants.cppm"]
mode = "run"
result = 42
*/
import semantic_member_pair_constants;
int main() { return S<1, 2>{}.f(Type<1, 13>{}, Type<2, 29>{}); }
