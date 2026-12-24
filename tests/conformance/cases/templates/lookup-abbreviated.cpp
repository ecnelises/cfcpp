/* cf-test
purpose = "An abbreviated template uses the original overload set even after a later specialization is cached"
clauses = ["temp.dep.candidate", "dcl.fct"]
mode = "run"
result = 42
*/
int pick(long) { return 42; }
int run(auto x) { return pick(x); }
template <class T> int pick(T) { return 0; }
int main() {
  int direct = pick(0);
  return direct + run(0);
}
