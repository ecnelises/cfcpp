/* cf-test
purpose = "Distinguish integer arguments from an already formed specialization."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_nontype.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_nontype;
int main() { return add<2>(20) + add<3>(17); }
