/* cf-test
purpose = "Two static member overloads introduced from separate bases form a single candidate set"
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
struct First {
  static int read(long) { return 40; }
};
struct Second {
  static int read(int) { return 2; }
};
struct Joined : First, Second {
  using First::read;
  using Second::read;
};
int main() { return Joined::read(0L) + Joined::read(0); }
