/* cf-test
purpose = "Do not search for a separate overloaded addition inside built-in compound assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
enum Flag { Two = 2 };
struct Proxy {
  int n = 40;
  operator int &() { return n; }
};
int operator+(int, Flag) { return 17; }
int main() {
  Proxy p;
  return p += Two;
}
