/* cf-test
purpose = "Keep direct nested array initialization viable alongside a move constructor."
clauses = ["over.best.ics", "over.ics.list"]
mode = "run"
result = 42
*/
struct Entry {
  Entry(int, int) {}
  Entry(Entry &&) {}
};
struct Wrapped {
  int n;
};
int submit(Entry) { return 0; }
int submit(int (&&values)[1][2]) { return values[0][0] * values[0][1]; }
int main() { return submit({{6, 7}}); }
