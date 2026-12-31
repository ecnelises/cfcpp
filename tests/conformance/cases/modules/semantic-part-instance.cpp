/* cf-test
purpose = "Form a specialization of a partition class template in a new alias."
clauses = ["module.unit", "module.import", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_part_instance_0.cppm","units/semantic_part_instance.cppm"]
*/
import semantic_part_instance;

int main() { return use(Num{40}); }
