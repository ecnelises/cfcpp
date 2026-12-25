/* cf-test
purpose = "Preserve private, protected, and public access specifiers on class bases, fields, and methods across semantic module interfaces."
clauses = ["module.interface", "class.access"]
mode = "run"
result = 42
units = ["units/semantic_access_control.cppm"]
*/
import semantic_access_control;

struct SubAccount : Account {
  constexpr SubAccount(int s, int b) : Account(s, b) {}
  int read_bonus() const { return bonus + protected_get(); }
};

struct SubProtected : ProtectedDerived {
  constexpr SubProtected(int v) : ProtectedDerived(v) {}
  int read_nested() const { return val + get_val(); }
};

int main() {
  Account a(5, 10);
  if (a.total() != 24)
    return 1;
  SubAccount sa(1, 5);
  if (sa.read_bonus() != 10)
    return 2;
  SubProtected sp(4);
  if (sp.read_nested() != 8)
    return 3;
  PrivateDerived pd(20);
  if (pd.read_private_base() != 20)
    return 4;
  return a.total() + sp.read_nested() + sa.read_bonus();
}
