/* cf-test
purpose = "Instantiate a template in the provider and reuse it in the importer."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_use.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_use;
int main() { return total() + add(11); }
