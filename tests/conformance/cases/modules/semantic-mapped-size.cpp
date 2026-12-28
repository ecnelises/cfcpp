/* cf-test
purpose = "Order imported concepts after substituting a fixed type into sizeof."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_size.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_size;
int main() { return choose(0); }
