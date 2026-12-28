/* cf-test
purpose = "Use a class alias for both the result and the parameter of a member function."
clauses = ["module.import", "dcl.typedef", "temp.inst"]
units = ["units/semantic_member_type_signature.cppm"]
mode = "run"
result = 42
*/
import semantic_member_type_signature;
int main() {
  using Y = X<int>;
  return Y{}.f(40);
}
