/* cf-test
purpose = "Resolve chained member template-ids from successive receivers."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_chain;
struct Inner {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
struct Target {
  template<class U> Inner inner() { return {}; }
};
int main() {
  Target x;
  return eval(x);
}
