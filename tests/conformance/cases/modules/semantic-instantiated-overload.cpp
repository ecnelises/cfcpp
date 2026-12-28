/* cf-test
purpose = "Keep an explicit instantiation distinct from a same-signature non-template overload."
clauses = ["module.interface", "temp.inst", "temp.explicit", "basic.link"]
units = ["units/semantic_instantiated_overload.cppm"]
mode = "run"
result = 42
*/
import semantic_instantiated_overload;
int main() { return rank(20) + rank<int>(19); }
