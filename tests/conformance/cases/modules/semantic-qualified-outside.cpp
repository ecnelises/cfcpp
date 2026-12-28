/* cf-test
purpose = "Resolve a non-template nested qualifier beginning with a type parameter."
clauses = ["module.reach", "temp.dep", "temp.inst", "temp.variadic"]
units = ["units/semantic_qualified_outside.cppm"]
mode = "run"
result = 42
*/
import semantic_qualified_outside;
struct Good {
  struct Nested {
    static constexpr int value = 42;
  };
};
int main() { return get<Good>(); }
