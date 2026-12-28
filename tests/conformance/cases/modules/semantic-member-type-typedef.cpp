/* cf-test
purpose = "The pointer and array in a shared typedef retain their own declarators."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_typedef;
int main() {
  using Y = X<int>;
  int x = 21;
  Y y{&x, {1, 21}};
  return *y.p + y.a[1];
}
