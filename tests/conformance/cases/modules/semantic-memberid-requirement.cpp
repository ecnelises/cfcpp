/* cf-test
purpose = "Fail a member template-id requirement for an ordinary member with the same name."
clauses = ["module.reach", "temp.names", "temp.dep"]
units = ["units/semantic_memberid_requirement.cppm"]
mode = "run"
result = 42
*/
import semantic_memberid_requirement;
struct Target {
  template<class T> constexpr int get() const { return sizeof(T) + 38; }
};
struct Bad {
  int get() { return 1; }
};
static_assert(HasRead<Target>);
static_assert(!HasRead<Bad>);
int main() { return 42; }
