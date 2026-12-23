/* cf-test
purpose = "A private virtual base remains accessible from the derived member."
clauses = ["class.mi","class.access.base"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
class L : virtual V {
public:
  int get() { return n; }
};
int main() {
  L l;
  return l.get();
}
