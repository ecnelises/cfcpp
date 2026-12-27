/* cf-test
purpose = "Explicit member instantiation binds a non-type argument even without ordinary parameters."
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct Answer {
  template<int N> int get() { return N; }
};
template int Answer::get<42>();
int main() { return Answer{}.get<42>(); }
