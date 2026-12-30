/* cf-test
purpose = "Complement the value of an unscoped enumeration."
clauses = ["over.built", "conv.prom"]
mode = "run"
result = 42
*/
enum E { v = 41 };
struct C {
  operator E() const { return v; }
};
int main() { return -(~C{}); }
