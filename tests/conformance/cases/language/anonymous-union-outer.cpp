/* cf-test
purpose = "Create both the outer union member and its selected direct submember."
clauses = ["class.union.anon","class.union"]
mode = "run"
result = 42
*/
union A {
  int i;
  union {
    int j;
    long k;
  };
};
int main() {
  A a;
  a.i = 1;
  a.j = 40;
  int k = a.j;
  a.k = 2;
  return k + a.k;
}
