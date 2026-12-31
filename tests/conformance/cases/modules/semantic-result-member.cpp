/* cf-test
purpose = "Use qualified deduced result types on both overloads of a member function."
clauses = ["module.import", "dcl.spec.auto", "dcl.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_member.cppm"]
*/
import semantic_result_member;

int main() {
  Holder<int> obj{40};
  obj.get() += 2;
  const Holder<int> &view = obj;
  return &view.get() == &obj.data ? view.get() : 0;
}
