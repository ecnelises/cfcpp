/* cf-test
purpose = "Each declarator keeps the pointer that belongs to the shared alias."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_pointers.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_pointers;
int main() {
  using Y = X<int>;
  int a = 10, b = 32;
  Y y{&a, &b};
  return *y.a + *y.b;
}
