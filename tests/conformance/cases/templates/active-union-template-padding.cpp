/* cf-test
purpose = "Ignore bytes outside the selected member after assigning a smaller variant"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union V {
  long long i;
  char c;
};
constexpr V make() {
  V v{123456789};
  v.c = 42;
  return v;
}
template <V v> const V *id() { return &v; }
int main() { return id<make()>() == id<V{.c = 42}>() ? 42 : 0; }
