/* cf-test
purpose = "An enum name before a scope operator finds the enumerator."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "run"
result = 42
*/
enum E { ok = 42 };
int E;
int main() { return E::ok; }
