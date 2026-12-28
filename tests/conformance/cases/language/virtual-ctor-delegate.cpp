/* cf-test
purpose = "Delegation into a base subobject uses the virtual base of the complete object."
clauses = ["class.mi", "class.base.init"]
mode = "run"
result = 42
*/
int n;
struct Root {
  int value;
  Root(int i) : value(i) { ++n; }
};
struct Mid : virtual Root {
  int x;
  Mid(int v) : Root(v), x(v + value) {}
  Mid() : Mid(4) {}
};
struct Last : Mid {
  int pad[6]{};
  Last() : Root(30), Mid() {}
};
int main() {
  Mid direct;
  Last derived;
  if (n != 2 || direct.value != 4 || derived.value != 30)
    return 1;
  return direct.x + derived.x;
}
