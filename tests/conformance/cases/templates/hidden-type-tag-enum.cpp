/* cf-test
purpose = "An enum key refers to a hidden unscoped enumeration."
clauses = ["basic.lookup.elab", "dcl.enum"]
mode = "run"
result = 42
*/
enum E { ok = 42 };
int E;
struct X {
  enum E e;
};
int main() { return X{ok}.e; }
