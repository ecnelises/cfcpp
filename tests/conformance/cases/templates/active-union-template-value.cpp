/* cf-test
purpose = "Merge equivalent union arguments across initializer forms and distinguish the active variant"
clauses = ["temp.type","class.union"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
template <U u> const U *id() { return &u; }
int main() {
  return id<U{1}>() == id<U{.a = 1}>() && id<U{.b = 1}>() != id<U{1}>() ? 42
                                                                        : 0;
}
