/* cf-test
purpose = "A constant pointer cannot retain the address of an unknown P2280 reference binding."
clauses = ["expr.const"]
years = [23, 26]
mode = "diagnose"
code = "E.constexpr"
*/
extern int &r;
constexpr int *p = &r; // cf-fail
int g = 1;
int &r = g;
int main() { return p != nullptr; }
