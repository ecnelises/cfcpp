/* cf-test
purpose = "Rewritten equality and relational candidates permit the user-defined operand on the right."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
#include <compare>
struct Id {
  int value;
  constexpr auto operator<=>(int rhs) const { return value<=>rhs; }
  constexpr bool operator==(int rhs) const { return value==rhs; }
};
int main(){return 42==Id{42} && 42>Id{16} && 42!=Id{7}?42:1;}
