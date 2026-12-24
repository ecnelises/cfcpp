/* cf-test
purpose = "Resolve a proxy arrow before looking up a hidden base class alias."
clauses = ["expr.ref", "basic.lookup.qual", "over.ref"]
mode = "run"
result = 42
*/
struct Base {
  int n = 42;
};
struct D : Base {
  using Target = Base;
};
struct Proxy {
  D *p;
  int calls = 0;
  D *operator->() {
    ++calls;
    return p;
  }
};
int main() {
  D d;
  Proxy proxy{&d};
  int n = proxy->Target::n;
  return proxy.calls == 1 ? n : 1;
}
