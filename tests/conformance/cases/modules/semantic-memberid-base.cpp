/* cf-test
purpose = "Dispatch an inherited template on the derived receiver."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_base.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_base;
struct A {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
struct First {
  int n = 3;
};
struct Target : First, A {};
int main() {
  Target x;
  return eval(x);
}
