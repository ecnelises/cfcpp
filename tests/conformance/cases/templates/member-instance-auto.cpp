/* cf-test
purpose = "The invented template parameter of an abbreviated member can be supplied on an explicit instantiation."
clauses = ["temp.explicit", "dcl.fct", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct Box {
  int get(auto n) { return n; }
};
template int Box::get<int>(int);
int main() { return Box{}.get(42); }
