/* cf-test
purpose = "Preserve the pointee identity of a partition forward declaration through its definition."
clauses = ["module.unit", "module.import", "basic.types", "dcl.ptr"]
mode = "run"
result = 42
units = ["units/semantic_part_class_identity_0.cppm","units/semantic_part_class_identity.cppm"]
*/
import semantic_part_class_identity;

int main() { return address()->value; }
