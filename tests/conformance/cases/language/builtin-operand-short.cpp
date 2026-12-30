/* cf-test
purpose = "Apply integral promotion before complementing a narrow unsigned value."
clauses = ["over.built", "conv.prom"]
mode = "run"
result = 42
*/
struct C {
  operator unsigned short() const { return 41; }
};
int main() { return -(~C{}); }
