/* cf-test
purpose = "Continue parsing an expression after a dereference or member access in a functional conversion."
clauses = ["dcl.ambig.res", "dcl.init", "expr.type.conv"]
mode = "run"
result = 42
*/
struct Record {
  int data;
};
struct Handle {
  Record *p;
  Handle(Record *value) : p(value) {}
  Record *operator->() { return p; }
};
int main() {
  Record record{20};
  Record *p = &record;
  int *q = &record.data;
  int a(int(*q + 2));
  int b(Handle(p)->data);
  return a + b;
}
