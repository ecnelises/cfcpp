/* cf-test
purpose = "A trailing constraint refers to the same parameter after a change of spelling."
clauses = ["dcl.fct", "temp.over.link", "temp.constr.decl"]
mode = "run"
result = 42
*/
int pick(auto left) requires (sizeof(left) == 4);
int pick(auto right) requires (sizeof(right) == 4) { return right; }
int main() { return pick(42); }
