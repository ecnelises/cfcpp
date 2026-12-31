/* cf-test
purpose = "Evaluate the object expression once before discarding it for an enumerator."
clauses = ["expr.ref", "expr.context"]
mode = "run"
result = 42
*/
struct Data { enum Status { ready = 40 }; };
int runs;
Data build() { ++runs; return {}; }
Data *get() { static Data d; ++runs; return &d; }
int main() {
  int first = build().Status::ready;
  int second = get()->Status::ready;
  return first == second ? first + runs : 0;
}
