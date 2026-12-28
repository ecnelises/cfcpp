/* cf-test
purpose = "Add pointee cv qualifiers to an object or void pointer without discarding existing qualification."
clauses = ["except.handle", "conv.qual", "conv.ptr"]
mode = "run"
result = 42
*/
struct A {
  int n = 21;
};
int main() {
  A a;
  const A *c = &a;
  volatile A *v = &a;
  int n = 0;
  try {
    throw c;
  } catch (void *) {
    return 1;
  } catch (volatile A *) {
    return 2;
  } catch (const volatile A *p) {
    n += p->n;
  }
  try {
    throw v;
  } catch (const void *) {
    return 3;
  } catch (const volatile void *p) {
    if (p == v)
      n += 21;
  }
  return n;
}
