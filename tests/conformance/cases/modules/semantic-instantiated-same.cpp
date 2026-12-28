/* cf-test
purpose = "Import the primary after two explicit instantiation definitions."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_same.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_same;
int main() { return twice(10) + twice(11L); }
